#include <stdio.h>

#include "esp_log.h"
#include "TTP223_Driver/TTP223_Driver.h"
#include "settings.h"

static const char *TAG = "SETTINGS";

timer_settings_t timer_settings = {
    .work_duration = 25,
    .intervals = 4,
    .short_break_duration = 5,
    .long_break_duration = 15
};

static const field_limits_t k_limits[SEL_COUNT] = {
    [SEL_WORK_DURATION]     = { .min = 15, .max = 90, .step = 5, .def = 25},
    [SEL_INTERVALS]         = { .min = 1, .max = 10, .step = 1, .def = 4},
    [SEL_SHORT_BREAK_DURATION]     = { .min = 5, .max = 30, .step = 5, .def = 5},
    [SEL_LONG_BREAK_DURATION]      = { .min = 10, .max = 60, .step = 5, .def = 15},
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
    if (press_count <= 3) {
        ESP_LOGI(TAG, "Press Count: %u", press_count);
        return press_count;
    }

    return -1;
}