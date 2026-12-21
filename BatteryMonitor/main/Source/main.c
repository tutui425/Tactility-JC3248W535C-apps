#include <stdbool.h>

#include <tt_app.h>
#include <tt_lvgl_toolbar.h>

/*
 * Tactility v0.7.0 does not export the ESP-IDF ADC oneshot/calibration
 * symbols to dynamically loaded .app files. Keep this app loadable and
 * report the limitation instead of importing unavailable symbols.
 *
 * Real battery measurement requires an ADC API exported by the firmware.
 */

static void on_show_app(AppHandle app, void *data, lv_obj_t *parent)
{
    (void)data;

    lv_obj_t *toolbar = tt_lvgl_toolbar_create_for_app(parent, app);
    lv_obj_align(toolbar, LV_ALIGN_TOP_MID, 0, 0);

    lv_obj_t *title = lv_label_create(parent);
    lv_label_set_text(title, "Battery Monitor");
    lv_obj_align(title, LV_ALIGN_TOP_MID, 0, 62);

    lv_obj_t *value = lv_label_create(parent);
    lv_label_set_text(value, "Voltage: unavailable");
    lv_obj_align(value, LV_ALIGN_TOP_MID, 0, 112);

    lv_obj_t *status = lv_label_create(parent);
    lv_label_set_text(status, "ADC access is not exported");
    lv_obj_align(status, LV_ALIGN_TOP_MID, 0, 158);

    lv_obj_t *details = lv_label_create(parent);
    lv_label_set_text(details,
        "Tactility v0.7.0 firmware\n"
        "does not expose ADC APIs\n"
        "to external .app applications.\n\n"
        "Firmware API support is required\n"
        "for real battery measurements.");
    lv_obj_align(details, LV_ALIGN_TOP_MID, 0, 205);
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
