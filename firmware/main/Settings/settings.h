#ifndef SETTINGS_H
#define SETTINGS_H

#include <stdio.h>

typedef struct {
    uint8_t work_duration; 
    uint8_t intervals;
    uint8_t short_break_duration; 
    uint8_t long_break_duration;
    bool sound;
} timer_settings_t;

typedef enum {
    SEL_WORK_DURATION,
    SEL_INTERVALS,
    SEL_SHORT_BREAK_DURATION,
    SEL_LONG_BREAK_DURATION,
    SEL_COUNT
} setting_field_t;

typedef struct {
    uint8_t min;
    uint8_t max;
    uint8_t step;
    uint8_t def;
} field_limits_t;

static const char *k_label_fmt[SEL_COUNT] = {
    "%02d:00", "%02d", "%02d:00", "%02d:00", "%c"
};

static const char *info_label[SEL_COUNT] = {
    "WORK", "INT", "S BREAK", "L BREAK", "SOUND"
};

extern timer_settings_t timer_settings;

extern setting_field_t s_field;
extern volatile bool timer_paused;
extern volatile bool timer_active;
extern volatile uint8_t current_field;

const field_limits_t *settings_get_limits(setting_field_t f);
void settings_load_defaults(timer_settings_t *s);
uint8_t get_current_settings_field(void);
void update_run_settings_field(int field, int tick_count);

#endif