#ifndef MOTOR_DRIVER_H
#define MOTOR_DRIVER_H

#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"
#include "driver/gpio.h"

#define ROTARY_CLK_PIN  GPIO_NUM_42
#define ROTARY_DT_PIN   GPIO_NUM_41
#define STEPS_PER_DETENT  4

static const int8_t enc_states[] = {
    0, -1, 1, 0,
    1, 0, 0, -1,
    -1, 0, 0, 1,
    0, 1, -1, 0
};

static QueueHandle_t encoder_queue = NULL;

typedef enum {
    ENC_DIR_CW  = 1,
    ENC_DIR_CCW = -1
} encoder_dir_t;

#define ROTARY_TASK_STACK_SIZE  2048
#define ROTARY_TASK_PRIORITY    2

extern volatile int tick_count;
extern volatile uint8_t current_field;

void encoder_task(void *pvParameters);
void encoder_init(void);
int get_encoder_count(void);

#endif