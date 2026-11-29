#include "ui.h"
#include "screen.h"
#include "State_Machine/app_state.h"
#include "motor_driver.h"
#include "settings.h"
#include "Settings/settings.h"
#include "TTP223_Driver/TTP223_Driver.h"
#include "esp_timer.h"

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

void update_field_cb(void) {
    current_field = get_current_settings_field();

    // Obtain the defaults of the current field
    const field_limits_t *limits = settings_get_limits(current_field);

    // Loop through tick outline and clear
    for (int i = 0; i < OUTLINE_COUNT; i++) {
        lv_obj_add_flag(objects.tick_outline[i], LV_OBJ_FLAG_HIDDEN);
    }

    switch (current_field) {
        
        case 0:
            // Work Duration Case

            // Looping through ticks and coloring in default ticks
            for (int i = 0; i < TICK_COUNT; i++) {
                if (i <= (limits->def / limits->step) - 1) {
                    lv_obj_set_style_line_color(objects.ticks[i], lv_color_hex(0xFF4D00), LV_PART_MAIN);
                }

                else {
                    lv_obj_set_style_line_color(objects.ticks[i], lv_color_hex(0x333333), LV_PART_MAIN);
                }
            }

            // Updating the Label
            lv_label_set_text_fmt(objects.timer_label, k_label_fmt[current_field], limits->def);
            break;

        case 1:
            // Interval Number Case

            // Looping through ticks and coloring in default ticks
            for (int i = 0; i < TICK_COUNT; i++) {
                if (i <= (limits->def / limits->step) - 1) {
                    lv_obj_set_style_line_color(objects.ticks[i], lv_color_hex(0xFF4D00), LV_PART_MAIN);
                }

                else {
                    lv_obj_set_style_line_color(objects.ticks[i], lv_color_hex(0x333333), LV_PART_MAIN);
                }
            }

            // Updating the Label
            lv_label_set_text_fmt(objects.timer_label, k_label_fmt[current_field], limits->def);
            break;

        case 2:
            // Short Break Duration Case 

            // Looping through ticks and coloring in default ticks
            for (int i = 0; i < TICK_COUNT; i++) {
                if (i <= (limits->def / limits->step) - 1) {
                    lv_obj_set_style_line_color(objects.ticks[i], lv_color_hex(0x008000), LV_PART_MAIN);
                }

                else {
                    lv_obj_set_style_line_color(objects.ticks[i], lv_color_hex(0x333333), LV_PART_MAIN);
                }
            }

            // Updating the Label
            lv_label_set_text_fmt(objects.timer_label, k_label_fmt[current_field], limits->def);
            break;
            

        case 3:
            // Long Break Duration Case

            // Looping through ticks and coloring in default ticks
            for (int i = 0; i < TICK_COUNT; i++) {
                if (i <= (limits->def / limits->step) - 1) {
                    lv_obj_set_style_line_color(objects.ticks[i], lv_color_hex(0x008000), LV_PART_MAIN);
                }

                else {
                    lv_obj_set_style_line_color(objects.ticks[i], lv_color_hex(0x333333), LV_PART_MAIN);
                }
            }

            // Updating the Label
            lv_label_set_text_fmt(objects.timer_label, k_label_fmt[current_field], limits->def);
            break;
    }
}

// void update_tick_cb(void *user_data) {
//     // Getting the limits
//     current_field = get_current_settings_field();
//     const field_limits_t *limits = settings_get_limits(current_field);

//     int encoder_count = get_encoder_count();

//     // Retreiving Minimum 
//     int min_tick = (limits->min / 5) - 1;

//     // Retreiving Maximum
//     int max_tick = (limits->max / 5) - 1;

//     ESP_LOGI("UI", "Encoder Count: %d", encoder_count);
//     ESP_LOGI("UI", "Current Limit Min Tick: %d", min_tick);
//     ESP_LOGI("UI", "Current Limt Max Tick: %d", max_tick);

//     // Update tick count if current count is less than max or greater than min
//     if (((encoder_count + (limits->def / 5) - 1) <= max_tick) && ((encoder_count + (limits->def / 5) - 1) >= min_tick)) {
//         ESP_LOGI("UI", "Tick is within Bounds!!!");

//         int raw_tick = encoder_count + ((limits->def / 5) - 1);
//         int tick = raw_tick;

//         if (tick < min_tick) tick = min_tick;
//         if (tick > max_tick) tick = max_tick;


//         ESP_LOGI("UI", "Tick Count: %d", tick);

//         for(int i = 0; i < TICK_COUNT; i++) {

//             if (i <= tick) {
//                 lv_obj_set_style_line_color(objects.ticks[i], lv_color_hex(0xFF4D00), LV_PART_MAIN);
//             }

//             else {
//                 lv_obj_set_style_line_color(objects.ticks[i], lv_color_hex(0x333333), LV_PART_MAIN);
//             }

//         }

//         int wrapped = tick - TICK_COUNT + 1;
//         // int wrapped = n - TICK_COUNT;

//         // Need to troubleshoot the tick[0] not showing highlight

//         for (int j = 0; j < OUTLINE_COUNT; j++) {
//             // if (i < wrapped) lv_obj_remove_flag(objects.tick_outline[i], LV_OBJ_FLAG_HIDDEN);
//              // else lv_obj_add_flag(objects.tick_outline[i], LV_OBJ_FLAG_HIDDEN);
//             if (j < wrapped) {
//                 lv_obj_remove_flag(objects.tick_outline[j], LV_OBJ_FLAG_HIDDEN);
//             }

//             else {
//                 lv_obj_add_flag(objects.tick_outline[j], LV_OBJ_FLAG_HIDDEN);
//             }
//         }

//         // Update label with proper value
//         lv_label_set_text_fmt(objects.timer_label, "%02d:00", (tick + 1) * 5);
//         ESP_LOGI("UI", "");
//     }

//     else {
//         ESP_LOGI("UI", "Statement is evaluated to false...");
//     }
// }

void update_tick_cb(void *user_data) {
    // Getting the limits
    current_field = get_current_settings_field();
    const field_limits_t *limits = settings_get_limits(current_field);

    int tick = get_encoder_count() + (limits->def / limits->step) - 1;

    int min_tick = (limits->min / limits->step) - 1;
    int max_tick = (limits->max / limits->step) - 1;

    // Adding floor/Celling to tick value
    if (tick < min_tick) tick = min_tick;
    if (tick > max_tick) tick = max_tick;

    // Looping through Tick and Updating BG color
    for(int i = 0; i < TICK_COUNT; i++) {
        // Color time fields red and rest fields green
        if (s_field == 0 || s_field == 1) {
            lv_obj_set_style_line_color(objects.ticks[i], 
            lv_color_hex(i <= tick ? 0xFF4D00 : 0x333333), LV_PART_MAIN);
        }
        else {
            lv_obj_set_style_line_color(objects.ticks[i], 
            lv_color_hex(i <= tick ? 0x008000 : 0x333333), LV_PART_MAIN);
        }
    }

    // Updating the tick outline if necessary
    int wrapped = tick - TICK_COUNT + 1;

    for (int j = 0; j < OUTLINE_COUNT; j++) {
        if (j < wrapped) {
            lv_obj_remove_flag(objects.tick_outline[j], LV_OBJ_FLAG_HIDDEN);
        }

        else {
            lv_obj_add_flag(objects.tick_outline[j], LV_OBJ_FLAG_HIDDEN);
        }
    }

    // Update label with proper value
    lv_label_set_text_fmt(objects.timer_label, k_label_fmt[current_field], (tick + 1) * limits->step);
}

void update_time_lbl_cb() {
    int16_t remaining_time = app_get_remaining();

    if (remaining_time != last) {
        lv_label_set_text_fmt(objects.timer_label, "%02d:%02d", remaining_time / 60, remaining_time % 60);
    
        last = remaining_time;
    }
}

void update_countdown_ticks(uint8_t step) {
    // UI Currently does not decrement outlines if there are any...

    int chunk = step * 60; // Seconds per Tick

    // Get the remaining seconds
    int16_t remaining_time = app_get_remaining();
    ESP_LOGI("UI", "Remaing time in Min: %02d", remaining_time / 60);

    int lit = (remaining_time + chunk - 1) / chunk;
    
    ESP_LOGI("UI", "The highest postion Tick: %d", lit);
    static int last_lit = -1;
    if(lit == last_lit) return;
    last_lit = lit;

    // Checking if Outlines need to show
    int wrapped = lit - TICK_COUNT;


    if (remaining_time > TICK_COUNT * 5) {
        for (int j = 0; j < OUTLINE_COUNT; j++) {
            if (j < wrapped) {
                lv_obj_remove_flag(objects.tick_outline[j], LV_OBJ_FLAG_HIDDEN);
            }

            else {
                lv_obj_add_flag(objects.tick_outline[j], LV_OBJ_FLAG_HIDDEN);
            }
        }
    }

    for (int i = 0; i < TICK_COUNT; i++) {
        if (s_field == 0) {
                lv_obj_set_style_line_color(objects.ticks[i], 
                    lv_color_hex(i < lit ? 0xFF4D00 : 0x333333), LV_PART_MAIN);
        }
        
        if (s_field == 2 || s_field == 3) {
            lv_obj_set_style_line_color(objects.ticks[i], 
                lv_color_hex(i < lit ? 0x008000 : 0x333333), LV_PART_MAIN);
        }
    }
}

void flash_tick_cb(lv_timer_t *t) {
    bool on = (s_flashes_left % 2) == 0;

    for (int i = 0; i < TICK_COUNT; i++) {
        lv_obj_set_style_line_color(objects.ticks[i], 
            lv_color_hex(on ? 0xFFFFFF : 0x333333), LV_PART_MAIN);
    }

    if (--s_flashes_left <= 0) {
        lv_timer_delete(t);
    }
}

void start_flashes(void) {
    s_flashes_left = 10;
    lv_timer_create(flash_tick_cb, 200, NULL);
}