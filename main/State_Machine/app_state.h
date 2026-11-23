#ifndef APP_STATE_H
#define APP_STATE_H

#include <stdio.h>

typedef enum {
    STATE_SELECTION,
    STATE_RUNNING,
    STATE_PAUSED,
    STATE_BREAK,
    STATE_DONE
} app_state_t;

volatile static app_state_t current_state;

uint16_t app_get_remaining(void);
void countdown(int time);
#endif