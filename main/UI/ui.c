#include "ui.h"
#include "screen.h"
#include "app_state.h"
#include "motor_driver.h"
#include "settings.h"
#include "Settings/settings.h"
#include "TTP223_Driver/TTP223_Driver.h"

#include "esp_log.h"
// #include "actions.h"

#include <string.h>

static uint16_t last = 0xFFFF;
static int16_t currentScreen = -1;

lv_obj_t *getLvglObjectFromIndex(int32_t index) {
    if (index == -1) {
        return 0;
    }
    return ((lv_obj_t **)&objects)[index];
}

void loadScreen(enum ScreensEnum screenId) {
    currentScreen = screenId - 1;
    lv_obj_t *screen = getLvglObjectFromIndex(currentScreen);
    lv_scr_load_anim(screen, LV_SCR_LOAD_ANIM_NONE, 0, 0, true);
}

void UI_Init() {
    init_screens();
    loadScreen(SCREEN_ID_TIMER_SCREEN);
}

// void ui_tick() {
//     tick_screen(currentScreen);
// }

void update_tick_cb(void *user_data) {
    // Getting the limits
    const field_limits_t *limits = settings_get_limits(SEL_WORK_DURATION);

    int encoder_count = get_encoder_count();

    // Retreiving Minimum 
    int min_tick = (limits->min / 5) - 1;

    // Retreiving Maximum
    int max_tick = (limits->max / 5) - 1;

    ESP_LOGI("UI", "Encoder Count: %d", encoder_count);
    ESP_LOGI("UI", "Current Limit Min Tick: %d", min_tick);
    ESP_LOGI("UI", "Current Limt Max Tick: %d", max_tick);

    // Update tick count if current count is less than max or greater than min
    if (((encoder_count + (limits->def / 5)) <= max_tick) && ((encoder_count + (limits->def / 5)) >= min_tick)) {
        ESP_LOGI("UI", "Tick is within Bounds!!!");

        int raw_tick = encoder_count + (limits->def / 5);
        int tick = raw_tick;

        if (tick < min_tick) tick = min_tick;
        if (tick > max_tick) tick = max_tick;


        ESP_LOGI("UI", "Tick Count: %d", tick);

        for(int i = 1; i <= TICK_COUNT; i++) {

            if (i <= tick) {
                lv_obj_set_style_line_color(objects.ticks[i], lv_color_hex(0xFF4D00), LV_PART_MAIN);
            }

            else {
                lv_obj_set_style_line_color(objects.ticks[i], lv_color_hex(0x333333), LV_PART_MAIN);
            }

        }

        if (tick >= TICK_COUNT) {
            int wrapped = tick % TICK_COUNT;
            // int wrapped = n - TICK_COUNT;

            // Need to troubleshoot the tick[0] not showing highlight
            // Also need to make it where decrementing gets rid of highlight

            for (int i = 0; i < OUTLINE_COUNT; i++) {
                // if (i < wrapped) lv_obj_remove_flag(objects.tick_outline[i], LV_OBJ_FLAG_HIDDEN);
                // else lv_obj_add_flag(objects.tick_outline[i], LV_OBJ_FLAG_HIDDEN);

                lv_obj_remove_flag(objects.tick_outline[wrapped], LV_OBJ_FLAG_HIDDEN);
            }
        }

        // Update label with proper value
        lv_label_set_text_fmt(objects.timer_label, "%02d:00", (tick + 1) * 5);
    }

    else {
        ESP_LOGI("UI", "Statement is evaluated to false...");
    }
}

void update_time_lbl_cb() {
    uint16_t remaining_time = app_get_remaining();

    if (remaining_time != last) {
        last = remaining_time;

        lv_label_set_text_fmt(objects.timer_label, "%02d:%02d", remaining_time / 60, remaining_time % 60);
    }
}