#ifndef UI_H
#define UI_H

#include "lvgl.h"
#include "screen.h"
#include "Motor_Driver/motor_driver.h"

extern volatile bool button_pressed;
extern volatile uint8_t press_count;
extern volatile bool timer_active;
extern volatile bool timer_paused;

extern volatile int tick_count;


void UI_Init();
void ui_tick();

void loadScreen(enum ScreensEnum screenId);
void update_tick_cb(void *user_data);

#endif /*UI_H*/