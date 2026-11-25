#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "esp_log.h"
#include "UI/ui.h"
#include "settings.h"

#include "TTP223_Driver.h"

static const char *TAG = "TTP223_Driver";

volatile bool button_pressed = false;
volatile uint8_t press_count = 0;

void ttp223_task(void *pvParameters) {
    gpio_config_t io_conf = {
        .pin_bit_mask = (1ULL << TTP223_PIN),
        .mode = GPIO_MODE_INPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_ENABLE,
        .intr_type = GPIO_INTR_DISABLE
    };
    gpio_config(&io_conf);

    bool is_latched = false;

    // Attach the ISR Service 

    ESP_LOGI(TAG, "TTP223 task started, monitoring pin %d", TTP223_PIN);

    while (1) {
        
        // ulTaskNotifyTake(pdTRUE, portMAX_DELAY); // Wait for notification from ISR
        int current_state = gpio_get_level(TTP223_PIN);

        // Case to detect rising edge and latch the state
        if (current_state == 1 && !is_latched) {
            is_latched = true;
            ESP_LOGI(TAG, "TTP223 touch detected!");
        } 
        
        // Case to reset the latch if the button is released
        else if (current_state == 0 && is_latched) {
            ESP_LOGI(TAG, "TTP223 touch released!");

            // Handle release events
            button_pressed = true;

            // Save current Field data to settings structure
            update_run_settings_field(press_count, tick_count);

            press_count++;
            
            // Trigger UI to update
            update_field_cb();
            
            is_latched = false;   
        }

        // Software Debounce
        vTaskDelay(pdMS_TO_TICKS(10)); // 50ms debounce delay
    }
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