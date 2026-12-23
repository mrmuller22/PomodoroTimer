#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "esp_log.h"
#include "UI/ui.h"
#include "settings.h"
#include "State_Machine/app_state.h"

#include "TTP223_Driver.h"

static const char *TAG = "TTP223_Driver";

volatile bool button_pressed = false;
volatile uint32_t count = 0;

void ttp223_task(void *pvParameters) {
    gpio_config_t io_conf = {
        .pin_bit_mask = (1ULL << TTP223_PIN),
        .mode = GPIO_MODE_INPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_ENABLE,
        .intr_type = GPIO_INTR_DISABLE
    };
    gpio_config(&io_conf);
    // gpio_set_level(TTP223_PIN, 0);

    bool is_latched = false;
    bool wait_for_lift = false;

    // Attach the ISR Service 

    ESP_LOGI(TAG, "TTP223 task started, monitoring pin %d", TTP223_PIN);

    while (1) {
        
        // ulTaskNotifyTake(pdTRUE, portMAX_DELAY); // Wait for notification from ISR
        int current_state = gpio_get_level(TTP223_PIN);

        // ESP_LOGI(TAG, "Count: %d", count);
        if (wait_for_lift) {
            if (current_state == 0) {
                wait_for_lift = false;
            }
        }

        // // Case to detect rising edge and latch the state
        if (current_state == 1 && !is_latched && !wait_for_lift) {
            is_latched = true;
            count = 0;
            ESP_LOGI(TAG, "Rising Edge of Touch Detected!");
        } 
        
        // Case to reset the latch if the button is released
        else if (current_state == 0 && is_latched) {
            ESP_LOGI(TAG, "TTP223 touch released!");

            // Handle release events
            // button_pressed = true;

            // Sending Button Release Event to Queue
            app_post_event(EVT_BUTTON_RELEASE);

            // Resetting the Latch Variable
            is_latched = false;   
        }

        // Case when touch detected and it has been detected
        else if (current_state == 1 && is_latched) {
            count++;

            // If been held for 2 seconds
            if (count >= 200) {
                ESP_LOGI(TAG, "Button Held for 2 seconds, forcing release");

                // Sending Button Holding Event to Queue
                app_post_event(EVT_BUTTON_HELD);

                // Resetting Variables
                is_latched = false;
                wait_for_lift = true;
                count = 0;
            }
        }

        // Software Debounce
        vTaskDelay(pdMS_TO_TICKS(10)); // 50ms debounce delay
    }
}

void touch_init(void) {
    xTaskCreate(
        ttp223_task, 
        "ttp223_task", 
        TTP223_TASK_STACK_SIZE, 
        NULL, 
        TTP223_TASK_PRIORITY,
        NULL
    );
}

// void app_main(void) {
//     xTaskCreate(
//         ttp223_task, 
//         "ttp223_task", 
//         TTP223_TASK_STACK_SIZE, 
//         NULL, 
//         TTP223_TASK_PRIORITY, 
//         NULL
//     );
// }