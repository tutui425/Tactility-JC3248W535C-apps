#include <app/event.h>
#include <app/scheduler.h>
#include <lvgl_window_manager/window_manager.h>
#include <tactility/check.h>
#include <tactility/device.h>
#include <tactility/drivers/power_supply.h>
#include <lvgl.h>
#include <lvgl/widgets/toolbar.h>
#include <stdbool.h>
#include <stdio.h>

typedef struct {
    lv_obj_t* percent;
    lv_obj_t* voltage;
    lv_obj_t* charging;
    lv_obj_t* status;
    struct Device* supply;
    lv_timer_t* refresh_timer;
} BatteryUi;

static BatteryUi ui;

static void set_value(lv_obj_t* label, const char* text) {
    if (label != NULL) lv_label_set_text(label, text);
}

static void refresh_battery(lv_timer_t* timer) {
    (void) timer;
    char text[64];

    if (ui.supply == NULL) {
        struct Device* found = NULL;
        if (device_get_first_active_by_type(&POWER_SUPPLY_TYPE, &found) == ERROR_NONE) {
            if (power_supply_powers_system(found)) {
                ui.supply = found;
            } else {
                device_put(found);
            }
        }
    }

    if (ui.supply == NULL) {
        set_value(ui.percent, "--%");
        set_value(ui.voltage, "Tensão: indisponível");
        set_value(ui.charging, "Carregamento: indisponível");
        set_value(ui.status, "Nenhum dispositivo de bateria do sistema foi exposto pelo firmware.");
        return;
    }

    bool got_any = false;
    union PowerSupplyPropertyValue value;

    if (power_supply_supports_property(ui.supply, POWER_SUPPLY_PROP_CAPACITY) &&
        power_supply_get_property(ui.supply, POWER_SUPPLY_PROP_CAPACITY, &value) == ERROR_NONE) {
        snprintf(text, sizeof(text), "%d%%", value.int_value);
        set_value(ui.percent, text);
        got_any = true;
    } else {
        set_value(ui.percent, "--%");
    }

    if (power_supply_supports_property(ui.supply, POWER_SUPPLY_PROP_VOLTAGE) &&
        power_supply_get_property(ui.supply, POWER_SUPPLY_PROP_VOLTAGE, &value) == ERROR_NONE) {
        snprintf(text, sizeof(text), "Tensão: %.3f V", value.int_value / 1000.0);
        set_value(ui.voltage, text);
        got_any = true;
    } else {
        set_value(ui.voltage, "Tensão: indisponível");
    }

    if (power_supply_supports_property(ui.supply, POWER_SUPPLY_PROP_IS_CHARGING) &&
        power_supply_get_property(ui.supply, POWER_SUPPLY_PROP_IS_CHARGING, &value) == ERROR_NONE) {
        set_value(ui.charging, value.int_value ? "Carregamento: conectado" : "Carregamento: não carregando");
        got_any = true;
    } else {
        set_value(ui.charging, "Carregamento: indisponível");
    }

    set_value(ui.status, got_any ? "Leitura recebida da HAL do Tactility." :
              "Dispositivo encontrado, mas sem propriedades de bateria disponíveis.");
}

static void create_widgets(lv_obj_t* parent, void* user_data) {
    (void) user_data;
    lv_obj_t* toolbar = lvgl_toolbar_create(parent, "Pocket Battery");
    lv_obj_align(toolbar, LV_ALIGN_TOP_MID, 0, 0);

    ui.percent = lv_label_create(parent);
    lv_label_set_text(ui.percent, "--%");
    lv_obj_set_style_text_font(ui.percent, &lv_font_montserrat_32, 0);
    lv_obj_align(ui.percent, LV_ALIGN_TOP_MID, 0, 82);

    ui.voltage = lv_label_create(parent);
    lv_label_set_text(ui.voltage, "Tensão: --");
    lv_obj_align(ui.voltage, LV_ALIGN_TOP_MID, 0, 155);

    ui.charging = lv_label_create(parent);
    lv_label_set_text(ui.charging, "Carregamento: --");
    lv_obj_align(ui.charging, LV_ALIGN_TOP_MID, 0, 195);

    ui.status = lv_label_create(parent);
    lv_label_set_text(ui.status, "Procurando bateria...");
    lv_label_set_long_mode(ui.status, LV_LABEL_LONG_WRAP);
    lv_obj_set_width(ui.status, 280);
    lv_obj_align(ui.status, LV_ALIGN_TOP_MID, 0, 250);

    refresh_battery(NULL);
    ui.refresh_timer = lv_timer_create(refresh_battery, 2000, NULL);
}

int main(int argc, char* argv[]) {
    (void) argc;
    (void) argv;
    AppInstanceId app_instance_id = app_scheduler_current_app_id();

    struct TaskEventGroup event_group = {0};
    task_event_group_construct(&event_group);
    struct AppEventSubscription sub = {0};
    check(app_event_subscribe(&sub, &event_group) == ERROR_NONE);

    WindowId window = window_manager_create(app_instance_id, create_widgets, NULL);
    bool should_close = false;
    while (!should_close) {
        task_event_group_wait_any(&event_group, NULL, portMAX_DELAY);
        struct AppEvent event;
        while (app_event_poll(&sub, &event) == ERROR_NONE) {
            if (event.type == APP_EVENT_CLOSE) {
                should_close = true;
                break;
            }
        }
    }

    if (ui.refresh_timer != NULL) {
        lv_timer_delete(ui.refresh_timer);
        ui.refresh_timer = NULL;
    }
    if (ui.supply != NULL) {
        device_put(ui.supply);
        ui.supply = NULL;
    }
    window_manager_remove(window);
    check(app_event_unsubscribe(&sub) == ERROR_NONE);
    task_event_group_destruct(&event_group);
    return 0;
}
