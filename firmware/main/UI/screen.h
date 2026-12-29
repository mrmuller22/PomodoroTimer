#ifndef SCREEN_H
#define SCREEN_H

#include <lvgl.h>
// Screens

#define DEG_TO_RAD (3.14159265f / 180.0f)
#define TICK_COUNT 12
#define OUTLINE_COUNT   6

enum ScreensEnum {
    _SCREEN_ID_FIRST = 1,
    SCREEN_ID_TIMER_SCREEN = 1,
    _SCREEN_ID_LAST = 1
};

typedef struct _objects_t {
    // Screens
    lv_obj_t *timer_screen;

    // Widgets
    lv_obj_t *ticks[TICK_COUNT];
    lv_obj_t *tick_outline[6];
    lv_obj_t *timer_label;
    lv_obj_t *info_label;

} objects_t;

extern objects_t objects;

void init_screens();



#endif /*EEZ_LVGL_UI_SCREENS_H*/