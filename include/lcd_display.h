#ifndef __LCD_DISPLAY__
#define __LCD_DISPLAY__
#include <Arduino.h>
#include "LiquidCrystal_I2C.h"
#include "ipc.h"

void lcd_display_task(void *pvParameters);

#endif
