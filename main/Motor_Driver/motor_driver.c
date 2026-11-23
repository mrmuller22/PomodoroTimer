#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "esp_log.h"
#include "settings.h"

#include "motor_driver.h"
#include "UI/ui.h"

static const char *TAG = "Motor_Driver";

volatile int tick_count = 0;

static void IRAM_ATTR encoder_isr_handler(void *arg) {
    static uint8_t old_AB = 3; // Assumes idle HIGH (0b11)
    static int8_t step_accum = 0;

    old_AB <<= 2;
    uint8_t current_state = (gpio_get_level(ROTARY_CLK_PIN) << 1) | gpio_get_level(ROTARY_DT_PIN);
    old_AB |= (current_state & 0x03);

    step_accum += enc_states[(old_AB & 0x0f)];

    if (step_accum >= STEPS_PER_DETENT) {
        step_accum = 0;
        encoder_dir_t dir = ENC_DIR_CW;
        xQueueSendFromISR(encoder_queue, &dir, NULL);
    } else if (step_accum <= -STEPS_PER_DETENT) {
        step_accum = 0;
        encoder_dir_t dir = ENC_DIR_CCW;
        xQueueSendFromISR(encoder_queue, &dir, NULL);
    }
}

void encoder_init(void) {
    encoder_queue = xQueueCreate(16, sizeof(encoder_dir_t));

    gpio_config_t io_conf = {
        .pin_bit_mask = (1ULL << ROTARY_CLK_PIN) | (1ULL << ROTARY_DT_PIN),
        .mode = GPIO_MODE_INPUT,
        .pull_up_en = GPIO_PULLUP_ENABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_ANYEDGE
    };
    gpio_config(&io_conf);

    // Attach the ISR Service 
    gpio_install_isr_service(0);

    // Attach the same ISR handler to both CLK and DT pins
    gpio_isr_handler_add(ROTARY_CLK_PIN, encoder_isr_handler, NULL);
    gpio_isr_handler_add(ROTARY_DT_PIN, encoder_isr_handler, NULL);

    xTaskCreate(
        encoder_task,
        "encoder_task",
        ROTARY_TASK_STACK_SIZE,
        NULL,
        ROTARY_TASK_PRIORITY,
        NULL
    );

    ESP_LOGI(TAG, "Rotary Thread started...");
}

void encoder_task(void *pvParameters) {
    encoder_dir_t dir;
    int32_t cw_turns = 0;
    int32_t ccw_turns= 0;

    while (1) {
        // Blocks until a CW or CCW turn occurs (0% CPU usage while idle)
        if (xQueueReceive(encoder_queue, &dir, portMAX_DELAY)) {
            if (dir == ENC_DIR_CW) {
                tick_count++;
                cw_turns++;
                ESP_LOGI(TAG, "CW turn  | Total CW: %ld", cw_turns);

            } else if (dir == ENC_DIR_CCW) {
                tick_count--;
                ccw_turns++;
                ESP_LOGI(TAG, "CCW turn | Total CCW: %ld", ccw_turns);
            }
        }
    }
}
