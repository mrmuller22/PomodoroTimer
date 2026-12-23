#include "app_state.h"
#include <time.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_timer.h"
#include "esp_lvgl_port.h"

#include "motor_driver.h"
#include "ui.h"
#include "settings.h"
#include "Buzzer/buzzer.h"
#include "esp_log.h"

static const char *TAG = "APP_STATES";
static QueueHandle_t s_evt_queue;

volatile app_state_t current_app_state = STATE_SELECTION;
setting_field_t s_field = SEL_WORK_DURATION;
const field_limits_t *s_limits;
static volatile int16_t s_remaining_sec;
volatile bool flashing = false;

timer_settings_t s_settings;
uint8_t current_interval = 0;

void change_app_state(app_state_t next) {
    if (next == current_app_state) return;

    // Optional exit code for the leaving state
    switch (current_app_state) {
        case STATE_SELECTION: 
            timer_active = true;

            s_settings = timer_settings;

            s_remaining_sec = s_settings.work_duration * 60;

            s_limits = settings_get_limits(s_field);
            break;

        case STATE_RUNNING:
            if (next == STATE_BREAK) {
                s_field = 2;
                buzzer_beep(50, 50, 1);
            }
            
            if (next == STATE_PAUSED) {
                timer_active = false;
            }
            break;

        case STATE_PAUSED:
            ESP_LOGI("state", "Leaving Pause State, turning timer pause to false");
            timer_paused = false;
            timer_active = true;
            break;

        case STATE_BREAK:
            // if current interval is less than settings interval
            // set back to running state
            if (next == STATE_RUNNING) {
                s_field = 0;
                s_remaining_sec = s_settings.work_duration * 60;
            }

            button_press_count = 0;
            flashing = false;

            buzzer_beep(50, 50, 2);
            current_interval++;

            
            break;

        case STATE_DONE:
            
            break;

        default: break;
    }

    current_app_state = next;

    switch (current_app_state) {
        case STATE_SELECTION: 
            s_field = 0;
            lv_async_call(update_tick_cb, NULL);
            update_field_cb();

            break;

        case STATE_RUNNING:
            
            // Update lvgl Ticks to reflect remaining time
            
            update_time_lbl_cb();
            update_countdown_ticks(s_limits->step);

            ESP_LOGI("state", "Changed App State");
            break;

        case STATE_PAUSED:
            timer_paused = true;
            ESP_LOGI("state", "WAITING FOR BUTTON PRESS TO RESUME...");
            break;

        case STATE_BREAK:
            if (current_interval < s_settings.intervals - 1) {
                s_remaining_sec = s_settings.short_break_duration * 60;
            }
            
            else {
                s_remaining_sec = s_settings.long_break_duration * 60;
            }

            s_limits = settings_get_limits(s_field);

            // Update lvgl Ticks to reflect remaining time
            update_countdown_ticks(s_limits->step);
            update_time_lbl_cb();
            break;

        case STATE_DONE:
            // Playing ending chime
            buzzer_beep(100, 50, 3);

            // Reset all variables
            timer_active = false;
            timer_paused = false;
            current_interval = 0;
            s_field = 0;

            // Change state back to selection
            change_app_state(STATE_SELECTION);
            break;

        default: break;
    }
}

static void state_task(void *arg) {
    ESP_LOGI("state", "Started State Machine Thread");
    app_event_t evt;
    for (;;) {
        // Wait for an event; while in RUNNING or BREAK, wake every second to count down
        TickType_t wait = (current_app_state == STATE_RUNNING || current_app_state == STATE_BREAK)
                              ? pdMS_TO_TICKS(1000) : portMAX_DELAY; // Changed tick from 1000 for testing purpose

        // ESP_LOGI("state", "waiting, current state: %d", current_app_state);
        if (xQueueReceive(s_evt_queue, &evt, wait) == pdTRUE) {
            // ESP_LOGI("state", "Event evt: %d", evt);
            handle_event(evt);          
        } else {
            // ESP_LOGI("state", "TIMEOUT");
            tick_seconds();              // timeout = one second passed
        }
    }
}

void app_state_init(void) {
    s_evt_queue = xQueueCreate(10, sizeof(app_event_t));
    xTaskCreate(state_task, "State Machine", 4096, NULL, 3, NULL);
}

void app_post_event(app_event_t evt) {
    xQueueSend(s_evt_queue, &evt, 0);
}

static void handle_event(app_event_t evt) {
    switch (evt) {
        case EVT_ENCODER_CHANGED:
            // Encoder Change Event

            // Do nothing if State does not equal STATE_SELECTION
            if (current_app_state != STATE_SELECTION) return;

            break;

        case EVT_BUTTON_RELEASE:
            // Button Release Event

            if (current_app_state == STATE_SELECTION){
                // Save Current Field Value
                update_run_settings_field(s_field, tick_count);
                // Increment the field
                if (s_field < SEL_COUNT - 1) {
                    s_field++;

                    // Reset Encoder Baseline and change UI
                    update_field_cb();
                    // update_info_lb_cb();
                    tick_count = 0;
                } 

                else {
                    s_field = SEL_WORK_DURATION;
                    change_app_state(STATE_RUNNING);
                    break;
                }
            }

            if (current_app_state == STATE_RUNNING) {
                if (!timer_paused && timer_active) {
                    ESP_LOGI("state", "Current Timer State: %u, Current Timer Pause: %u", timer_active, timer_paused);
                    change_app_state(STATE_PAUSED);
                }
                break;
            }

            else if (current_app_state == STATE_PAUSED) {
                ESP_LOGI("state", "In Paused State Button Pressed Detected...");
                ESP_LOGI("state", "Current Timer State: %u, Current Timer Pause: %u", timer_active, timer_paused);
                if (timer_paused && !timer_active) {
                    ESP_LOGI("state", "Current Timer State: %u, Current Timer Pause: %u", timer_active, timer_paused);
                    ESP_LOGI("state", "Current State: ", current_app_state);
                    change_app_state(STATE_RUNNING);
                }
            }

            break;
        
        case EVT_BUTTON_HELD:
            ESP_LOGI("state", "Button Held Event, Held Count: %u", button_press_count);

            if (current_app_state == STATE_BREAK) {

                if (!flashing) {
                    ESP_LOGI("state", "Resetting Break Delay...");
                    
                    lv_lock();
                    start_flashes();
                    lv_unlock();

                    s_remaining_sec = 0;

                    vTaskDelay(pdMS_TO_TICKS(25));
                }
            }

            break;

        case EVT_TIMER_EXPIRED:
            // Timer Expired Event

            if (current_app_state == STATE_RUNNING) {
                change_app_state(STATE_BREAK);
            }

            else if (current_app_state == STATE_BREAK && current_interval < s_settings.intervals - 1) {
                change_app_state(STATE_RUNNING);
            }

            else if (current_interval == s_settings.intervals - 1) {
                change_app_state(STATE_DONE);
            }

            break;
    }
    ESP_LOGI(TAG, "Event: %d in State: %d", evt, current_app_state);
}

int16_t app_get_remaining(void) {
    return s_remaining_sec;
}

void tick_seconds() {
    
    if (s_remaining_sec >= 0) {

        // Updated LVGL Label with remaining time variables
        lv_lock();
        update_time_lbl_cb();

        update_countdown_ticks(s_limits->step);
        lv_unlock();

        s_remaining_sec--;
    }

    if (s_remaining_sec < 0) {
        app_post_event(EVT_TIMER_EXPIRED);
    }
}