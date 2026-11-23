#include "app_state.h"
#include <time.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "esp_log.h"

static const char *TAG = "APP_STATES";

static volatile app_state_t current_state = STATE_SELECTION;
static volatile uint16_t s_remaining_sec;



uint16_t app_get_remaining(void) {
    return s_remaining_sec;
}

void countdown(int time) {

    int minutes = time;
    int total_seconds = minutes * 60;

    while (total_seconds > 0) {
        int remaining_mins = (total_seconds / 60);
        int remaining_secs = (total_seconds % 60);

        ESP_LOGI(TAG, "Time Remaining: %02d:%02d", remaining_mins, remaining_secs);

        // Updated LVGL Label with remaining time variables
        s_remaining_sec = total_seconds;

        vTaskDelay(pdMS_TO_TICKS(1000));

        total_seconds--;
    }
}