#ifndef APP_STATE_H
#define APP_STATE_H

#include <stdio.h>
#include "settings.h"


typedef enum {
    STATE_SELECTION,
    STATE_RUNNING,
    STATE_PAUSED,
    STATE_BREAK,
    STATE_DONE
} app_state_t;

typedef enum {
    EVT_ENCODER_CHANGED,
    EVT_BUTTON_RELEASE,
    EVT_BUTTON_HELD,
    EVT_TIMER_EXPIRED
} app_event_t;

volatile static app_state_t current_app_state;
extern timer_settings_t s_settings;
static uint8_t current_interval = 0;
static uint8_t button_press_count = 0;
extern volatile bool flashing;

void change_app_state(app_state_t next);
void app_post_event(app_event_t evt);
void app_state_init(void);
static void handle_event(app_event_t evt);
int16_t app_get_remaining(void);
void tick_seconds();

#endif