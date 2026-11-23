#include "ui.h"
#include "screen.h"
#include "app_state.h"
#include "Settings/settings.h"
#include "TTP223_Driver/TTP223_Driver.h"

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

void update_time_lbl_cb() {
    uint16_t remaining_time = app_get_remaining();

    if (remaining_time != last) {
        last = remaining_time;

        lv_label_set_text_fmt(objects.timer_label, "%02u:%02u", remaining_time / 60, remaining_time % 60);
    }
}