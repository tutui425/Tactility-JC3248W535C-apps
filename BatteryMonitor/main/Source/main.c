#include <stdio.h>
#include <stdbool.h>

#include <tt_app.h>
#include <tt_lvgl_toolbar.h>

#include "esp_err.h"
#include "esp_log.h"
#include "esp_adc/adc_oneshot.h"
#include "esp_adc/adc_cali.h"
#include "esp_adc/adc_cali_scheme.h"

#define BATTERY_ADC_UNIT       ADC_UNIT_1
#define BATTERY_ADC_CHANNEL    ADC_CHANNEL_4 /* ESP32-S3 GPIO5 */
#define BATTERY_ADC_ATTEN      ADC_ATTEN_DB_12
#define BATTERY_DIVIDER_RATIO  1.33f
#define BATTERY_CAL_FACTOR    1.000f
#define BATTERY_CAL_OFFSET_V  0.000f
#define BATTERY_SAMPLE_COUNT  16
#define UPDATE_PERIOD_MS      1000

static const char *TAG = "BatteryMonitor";

static adc_oneshot_unit_handle_t adc_unit;
static adc_cali_handle_t adc_cal;
static bool adc_initialized;
static bool adc_calibrated;

static lv_obj_t *voltage_label;
static lv_obj_t *adc_label;
static lv_obj_t *percent_label;
static lv_obj_t *status_label;
static lv_obj_t *battery_bar;

/* Illustrative open-circuit voltage curve for ONE Li-ion cell.
 * Confirm chemistry/cell count and calibrate before relying on this value.
 */
static int estimate_percent(float volts)
{
    static const float v[] = {
        3.30f, 3.50f, 3.60f, 3.70f, 3.75f,
        3.80f, 3.90f, 4.00f, 4.10f, 4.20f
    };
    static const int p[] = { 0, 5, 10, 20, 30, 40, 55, 70, 85, 100 };

    if (volts <= v[0]) return 0;
    if (volts >= v[9]) return 100;

    for (int i = 0; i < 9; ++i) {
        if (volts <= v[i + 1]) {
            float f = (volts - v[i]) / (v[i + 1] - v[i]);
            return p[i] + (int)((p[i + 1] - p[i]) * f + 0.5f);
        }
    }
    return 0;
}

static esp_err_t battery_adc_init(void)
{
    adc_oneshot_unit_init_cfg_t unit_cfg = {
        .unit_id = BATTERY_ADC_UNIT
    };
    esp_err_t err = adc_oneshot_new_unit(&unit_cfg, &adc_unit);
    if (err != ESP_OK) return err;

    adc_oneshot_chan_cfg_t chan_cfg = {
        .atten = BATTERY_ADC_ATTEN,
        .bitwidth = ADC_BITWIDTH_DEFAULT
    };
    err = adc_oneshot_config_channel(adc_unit, BATTERY_ADC_CHANNEL, &chan_cfg);
    if (err != ESP_OK) return err;

    adc_cali_curve_fitting_config_t cal_cfg = {
        .unit_id = BATTERY_ADC_UNIT,
        .chan = BATTERY_ADC_CHANNEL,
        .atten = BATTERY_ADC_ATTEN,
        .bitwidth = ADC_BITWIDTH_DEFAULT
    };
    err = adc_cali_create_scheme_curve_fitting(&cal_cfg, &adc_cal);
    if (err == ESP_OK) {
        adc_calibrated = true;
    } else {
        ESP_LOGW(TAG, "ADC calibration scheme unavailable: %s", esp_err_to_name(err));
    }

    adc_initialized = true;
    return ESP_OK;
}

static esp_err_t battery_read(float *adc_volts, float *battery_volts)
{
    if (!adc_initialized || !adc_calibrated || !adc_volts || !battery_volts) {
        return ESP_ERR_INVALID_STATE;
    }

    int sum = 0;
    for (int i = 0; i < BATTERY_SAMPLE_COUNT; ++i) {
        int raw = 0;
        esp_err_t err = adc_oneshot_read(adc_unit, BATTERY_ADC_CHANNEL, &raw);
        if (err != ESP_OK) return err;
        sum += raw;
    }

    int raw_average = sum / BATTERY_SAMPLE_COUNT;
    int millivolts = 0;
    esp_err_t err = adc_cali_raw_to_voltage(adc_cal, raw_average, &millivolts);
    if (err != ESP_OK) return err;

    *adc_volts = millivolts / 1000.0f;
    *battery_volts = ((*adc_volts * BATTERY_DIVIDER_RATIO) *
                      BATTERY_CAL_FACTOR) + BATTERY_CAL_OFFSET_V;
    return ESP_OK;
}

static void update_battery(lv_timer_t *timer)
{
    (void)timer;

    float adc_v = 0.0f;
    float battery_v = 0.0f;
    char text[80];

    if (battery_read(&adc_v, &battery_v) != ESP_OK) {
        lv_label_set_text(voltage_label, "--.--- V");
        lv_label_set_text(adc_label, "ADC: unavailable");
        lv_label_set_text(percent_label, "--%");
        lv_label_set_text(status_label, "ADC calibration/read error");
        lv_bar_set_value(battery_bar, 0, LV_ANIM_OFF);
        return;
    }

    snprintf(text, sizeof(text), "Battery: %.3f V", battery_v);
    lv_label_set_text(voltage_label, text);

    snprintf(text, sizeof(text), "ADC input: %.3f V", adc_v);
    lv_label_set_text(adc_label, text);

    int percent = estimate_percent(battery_v);
    snprintf(text, sizeof(text), "%d%% estimated", percent);
    lv_label_set_text(percent_label, text);
    lv_bar_set_value(battery_bar, percent, LV_ANIM_ON);

    if (battery_v <= 3.50f) {
        lv_label_set_text(status_label, "Low voltage (estimate)");
    } else if (battery_v >= 4.15f) {
        lv_label_set_text(status_label, "Near full (estimate)");
    } else {
        lv_label_set_text(status_label, "Monitoring");
    }
}

static void on_show_app(AppHandle app, void *data, lv_obj_t *parent)
{
    (void)data;

    lv_obj_t *toolbar = tt_lvgl_toolbar_create_for_app(parent, app);
    lv_obj_align(toolbar, LV_ALIGN_TOP_MID, 0, 0);

    lv_obj_t *title = lv_label_create(parent);
    lv_label_set_text(title, "Battery Monitor");
    lv_obj_align(title, LV_ALIGN_TOP_MID, 0, 58);

    percent_label = lv_label_create(parent);
    lv_label_set_text(percent_label, "--% estimated");
    lv_obj_align(percent_label, LV_ALIGN_TOP_MID, 0, 100);

    battery_bar = lv_bar_create(parent);
    lv_obj_set_size(battery_bar, 230, 20);
    lv_bar_set_range(battery_bar, 0, 100);
    lv_bar_set_value(battery_bar, 0, LV_ANIM_OFF);
    lv_obj_align(battery_bar, LV_ALIGN_TOP_MID, 0, 135);

    voltage_label = lv_label_create(parent);
    lv_label_set_text(voltage_label, "Battery: --.--- V");
    lv_obj_align(voltage_label, LV_ALIGN_TOP_MID, 0, 180);

    adc_label = lv_label_create(parent);
    lv_label_set_text(adc_label, "ADC input: --.--- V");
    lv_obj_align(adc_label, LV_ALIGN_TOP_MID, 0, 210);

    status_label = lv_label_create(parent);
    lv_label_set_text(status_label, "Starting ADC...");
    lv_obj_align(status_label, LV_ALIGN_TOP_MID, 0, 250);

    esp_err_t err = battery_adc_init();
    if (err != ESP_OK) {
        ESP_LOGE(TAG, "ADC init failed: %s", esp_err_to_name(err));
        lv_label_set_text(status_label, "ADC initialization failed");
        return;
    }

    if (!adc_calibrated) {
        lv_label_set_text(status_label, "ADC calibration unavailable");
        return;
    }

    lv_timer_create(update_battery, UPDATE_PERIOD_MS, NULL);
    update_battery(NULL);
}

int main(int argc, char *argv[])
{
    (void)argc;
    (void)argv;

    tt_app_register((AppRegistration) {
        .onShow = on_show_app
    });
    return 0;
}
