#include <string.h>

#include "screen.h"
#include "Settings/settings.h"
// #include "actions.h"
#include "ui.h"
#include "math.h"

#include "esp_log.h"

static lv_point_precise_t tick_points[TICK_COUNT][2];
// lv_obj_t *ticks[TICK_COUNT];

objects_t objects;

void create_screen_timer_screen() {
    // Creating the Timer Screen
    lv_obj_t * obj = lv_obj_create(0);
    objects.timer_screen = obj;

    // Formatting the Timer Screen
    lv_obj_set_pos(obj, 0, 0);
    lv_obj_set_size(obj, 360, 360);
    lv_obj_set_scrollable(obj, false);
    lv_obj_set_style_bg_color(obj, lv_color_hex(0x000000), LV_PART_MAIN | LV_STATE_DEFAULT);
    {
        lv_obj_t *parent_obj = obj;
        {
            // Creating the Timer Label
            lv_obj_t *obj = lv_label_create(parent_obj);
            objects.timer_label = obj;
            lv_obj_center(obj);
            lv_label_set_text_fmt(obj, "%02u:00", timer_settings.work_duration);
            // lv_label_set_text(obj, "25:00");
            lv_obj_set_style_text_color(obj, lv_color_hex(0xFFFFFF), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_font(obj, &lv_font_montserrat_48, LV_PART_MAIN | LV_STATE_DEFAULT);
            
            // Creating the Info Label
            lv_obj_t *obj1 = lv_label_create(parent_obj);
            objects.info_label = obj1;
            lv_obj_align(obj1, LV_ALIGN_CENTER, 0, 40);
            lv_label_set_text_fmt(obj1, "WORK");
            lv_obj_set_style_text_color(obj1, lv_color_hex(0xFFFFFF), LV_PART_MAIN | LV_STATE_DEFAULT);
            lv_obj_set_style_text_font(obj1, &lv_font_montserrat_18, LV_PART_MAIN | LV_STATE_DEFAULT);

        
            // Calculate the Step of each tick
            float cx = 180.0f;
            float cy = 180.0f;
            float r_outer = 162.0f; // Outer edge of tick
            float r_inner = 135.0f; // Inner edge (40px tick length)

            // Getting Limit of Screen
            const field_limits_t *limits = settings_get_limits(SEL_WORK_DURATION);

            // Creating timer ticks
            for (int i = 0; i < TICK_COUNT; i++) {

                float angle_deg = ((i + 1) * 30.0f) - 90.0f;
                float angle_rad = angle_deg * DEG_TO_RAD;

                float cos_a = cosf(angle_rad);
                float sin_a = sinf(angle_rad);

                // Start point (inner) and End point (outer)
                tick_points[i][0].x = cx + r_inner * cos_a;
                tick_points[i][0].y = cy + r_inner * sin_a;
                tick_points[i][1].x = cx + r_outer * cos_a;
                tick_points[i][1].y = cy + r_outer * sin_a;

                // Creating Tick outline 
                if (i < 6) {
                    objects.tick_outline[i] = lv_line_create(parent_obj);
                    lv_line_set_points(objects.tick_outline[i], tick_points[i], 2);
                    lv_obj_set_style_line_width(objects.tick_outline[i], 31, LV_PART_MAIN);
                    lv_obj_set_style_line_rounded(objects.tick_outline[i], true, LV_PART_MAIN);
                    lv_obj_set_style_line_color(objects.tick_outline[i], lv_color_hex(0xFFFFFF), LV_PART_MAIN);
                    lv_obj_add_flag(objects.tick_outline[i], LV_OBJ_FLAG_HIDDEN);
                }

                // Create line widget
                objects.ticks[i] = lv_line_create(parent_obj);
                lv_line_set_points(objects.ticks[i], tick_points[i], 2);

                // Style thickness, color, and rounded ends
                lv_obj_set_style_line_width(objects.ticks[i], 25, LV_PART_MAIN);
                lv_obj_set_style_line_rounded(objects.ticks[i], true, LV_PART_MAIN);
                

                // Setting color of ticks to default selection
                if (i < (limits->def/5)) {
                    lv_obj_set_style_line_color(objects.ticks[i], lv_color_hex(0xFF4D00), LV_PART_MAIN);
                }

                else {
                    lv_obj_set_style_line_color(objects.ticks[i], lv_color_hex(0x333333), LV_PART_MAIN);
                }
            }
        }
    }
}

void init_screens() {
    /* Function to create the home screen at initialization */
    
    // Initialize screens
    // Create Home Screen
    create_screen_timer_screen();

}