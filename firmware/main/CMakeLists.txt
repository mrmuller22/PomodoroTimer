idf_component_register(
                        # SRCS 
                        #     "main.c"

                        SRC_DIRS 
                            "./Buzzer"
                            "./LCD_Driver/esp_lcd_st77916"
                            "./LCD_Driver"
                            "./LVGL_Driver"
                            "./Motor_Driver"
                            "./Settings"
                            "./State_Machine"
                            "./TTP223_Driver"
                            "./UI"
                            "."
                            
                        INCLUDE_DIRS 
                            "./Buzzer"
                            "./LCD_Driver/esp_lcd_st77916"
                            "./LCD_Driver"
                            "./LVGL_Driver"
                            "./Motor_Driver"
                            "./Settings"
                            "./State_Machine"
                            "./UI"
                            "."       
                        )
