#include <stdio.h>
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"

#include <buzzer.h>

static void buzzer_task(void *pvParameters) {
        gpio_config_t io_conf = {
        .pin_bit_mask = (1ULL << BUZZER_PIN),
        .mode = GPIO_MODE_OUTPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE,
    };
    gpio_config(&io_conf);
    gpio_set_level(BUZZER_PIN, 0);

    buzzer_pattern_t pattern;

    while (1) {

        if (xQueueReceive(buzzer_queue, &pattern, portMAX_DELAY) == pdTRUE) {
            for (uint8_t i = 0; i < pattern.count; i++) {
                gpio_set_level(BUZZER_PIN, 1);
                vTaskDelay(pdMS_TO_TICKS(pattern.on_ms));

                gpio_set_level(BUZZER_PIN, 0);
                if (i + 1 < pattern.count && pattern.off_ms > 0) {
                    vTaskDelay(pdMS_TO_TICKS(pattern.off_ms));
                }
            }
        }
    }
}

void buzzer_init(void) {
    buzzer_queue = xQueueCreate(5, sizeof(buzzer_pattern_t));

    xTaskCreate(buzzer_task, "buzzer_task", 2048, NULL, 3, NULL);
}

void buzzer_beep(uint32_t on_ms, uint32_t off_ms, uint8_t count) {

    if (buzzer_queue == NULL) {
        return;
    }

    buzzer_pattern_t pattern = {
        .on_ms = on_ms, 
        .off_ms = off_ms,
        .count = count,
    };

    xQueueSend(buzzer_queue, &pattern, 0);
}