#ifndef TTP223_DRIVER_H
#define TTP223_DRIVER_H

#include "driver/gpio.h"

#define TTP223_PIN GPIO_NUM_1
#define TTP223_TASK_STACK_SIZE 2048
#define TTP223_TASK_PRIORITY 2

extern volatile bool button_pressed;
extern volatile uint8_t press_count;


void ttp223_task(void *pvParameters);

#endif /* TTP223_DRIVER_H */