#include <stdio.h>

#include "esp_log.h"
#include "TTP223_Driver/TTP223_Driver.h"
#include "settings.h"
#include "app_state.h"

static const char *TAG = "SETTINGS";

timer_settings_t timer_settings = {
    .work_duration = 25,
    .intervals = 4,
    .short_break_duration = 5,
    .long_break_duration = 15,
    .sound = true,
};

static const field_limits_t k_limits[SEL_COUNT] = {
    [SEL_WORK_DURATION]     = { .min = 5, .max = 90, .step = 5, .def = 25}, // changed .min from 15
    [SEL_INTERVALS]         = { .min = 1, .max = 10, .step = 1, .def = 4},
    [SEL_SHORT_BREAK_DURATION]     = { .min = 5, .max = 30, .step = 5, .def = 5},
    [SEL_LONG_BREAK_DURATION]      = { .min = 10, .max = 60, .step = 5, .def = 15},
    // [SEL_SOUND]                    = { .min = 0, .max = 1, .step = 5, .def = 1}
};

volatile bool timer_active = false;
volatile bool timer_paused = false;
volatile uint8_t current_field = 0;

const field_limits_t *settings_get_limits(setting_field_t f) {
    return &k_limits[f];
}

void settings_load_defaults(timer_settings_t *s) {
    s->work_duration    = k_limits[SEL_WORK_DURATION].def;
    s->intervals        = k_limits[SEL_INTERVALS].def;
    s->short_break_duration = k_limits[SEL_SHORT_BREAK_DURATION].def;
    s->long_break_duration  = k_limits[SEL_LONG_BREAK_DURATION].def;
    
}

uint8_t get_current_settings_field(void) {
    ESP_LOGI(TAG, "Current s_field: %d", s_field);
    return s_field;
}

void update_run_settings_field(int field, int tick_count) {\

    uint8_t *settings_field = NULL;
    
    // Retreiving Field Limit
    const field_limits_t *limits = settings_get_limits(field);

    // Calculate Default Tick
    int def_tick = (limits->def / limits->step);

    // Calculating Field data
    int field_data = (def_tick + tick_count) * limits->step;

    switch (field) {
        case 0:
            settings_field = &timer_settings.work_duration; 
            break;

        case 1:
            settings_field = &timer_settings.intervals; 
            break;

        case 2:
            settings_field = &timer_settings.short_break_duration; 
            break;

        case 3:
            settings_field = &timer_settings.long_break_duration; 
            break;
    };

    *settings_field = field_data;

    // Log output to verify settings change
    // ESP_LOGI(TAG, "------------ Current Setting Fields ------------");
    // ESP_LOGI(TAG, "Work Duration: %02d:00", timer_settings.work_duration);
    // ESP_LOGI(TAG, "Intervals: %02d", timer_settings.intervals);
    // ESP_LOGI(TAG, "Short Break Duration: %02d:00", timer_settings.short_break_duration);
    // ESP_LOGI(TAG, "Long Break Duration: %02d:00", timer_settings.long_break_duration);
    // ESP_LOGI(TAG, "------------------------------------------------");
}