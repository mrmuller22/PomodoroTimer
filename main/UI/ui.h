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
extern volatile uint8_t current_field;
extern volatile bool flashing;

static int s_flashes_left;

void UI_Init();
void ui_tick();

void loadScreen(enum ScreensEnum screenId);
void update_field_cb(void);
void update_tick_cb(void *user_data);
void update_time_lbl_cb();
void update_countdown_ticks(uint8_t step);
void flash_tick_cb(lv_timer_t *t);
void start_flashes(void);

#endif /*UI_H*/