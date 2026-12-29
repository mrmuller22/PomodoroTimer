#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "UI/ui.h"
#include "LVGL_Driver/LVGL_Driver.h"
#include "lvgl.h"
#include "LCD_Driver/ST77916.h"
#include "TTP223_Driver/TTP223_Driver.h"
#include "Motor_Driver/motor_driver.h"
#include "app_state.h"
#include "Buzzer/buzzer.h"

void app_main(void)
{
    LCD_Init();
    LVGL_Init();
    UI_Init();

    buzzer_init();

    encoder_init();

    // Creating the touch sensor task
    xTaskCreate(
        ttp223_task, 
        "ttp223_task", 
        TTP223_TASK_STACK_SIZE, 
        NULL, 
        TTP223_TASK_PRIORITY,
        NULL
    );

    // Intializing State Machine Thread
    app_state_init();


    // Main loop for main task
    while (1) {
        lv_timer_handler();
        vTaskDelay(pdMS_TO_TICKS(10));
    }
}
