#ifndef BUZZER_H
#define BUZZER_H

#include "driver/gpio.h"

#define BUZZER_PIN GPIO_NUM_36

static QueueHandle_t buzzer_queue = NULL;

typedef struct {
    uint32_t on_ms;
    uint32_t off_ms;
    uint8_t count;
} buzzer_pattern_t;

void buzzer_init(void);
void buzzer_beep(uint32_t on_ms, uint32_t off_ms, uint8_t count);

#endif