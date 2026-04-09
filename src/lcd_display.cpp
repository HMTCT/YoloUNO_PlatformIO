#include "lcd_display.h"

// LCD at I2C 0x27, 16x2
LiquidCrystal_I2C lcd(0x27, 16, 2);

void lcd_display_task(void *pvParameters) {
    lcd.begin();
    lcd.backlight();

    const TickType_t waitTicks = pdMS_TO_TICKS(2000);

    while (1) {
        // Wait for a humidity update notification
        if (ipc_getHumiditySemaphore() != NULL) {
            if (xSemaphoreTake(ipc_getHumiditySemaphore(), waitTicks) == pdTRUE) {
                // Read latest sensor data
                SensorData_t s = ipc_getLastSensorData();

                // Read event bits to decide display state
                EventGroupHandle_t eg = ipc_getSensorEventGroup();
                bool normal = false, warning = false, critical = false;
                if (eg != NULL) {
                    EventBits_t bits = xEventGroupGetBits(eg);
                    normal = (bits & HUMIDITY_NORMAL_BIT) != 0;
                    warning = (bits & HUMIDITY_WARNING_BIT) != 0;
                    critical = (bits & HUMIDITY_CRITICAL_BIT) != 0;
                }

                // Choose display state: priority critical > warning > normal
                lcd.clear();
                if (critical) {
                    lcd.setCursor(0,0);
                    lcd.print("HUMIDITY CRITICAL");
                    lcd.setCursor(0,1);
                    lcd.print(String(s.humidity) + "%  Temp:" + String(s.temperature) + "C");
                } else if (warning) {
                    lcd.setCursor(0,0);
                    lcd.print("HUMIDITY WARNING ");
                    lcd.setCursor(0,1);
                    lcd.print(String(s.humidity) + "%  Temp:" + String(s.temperature) + "C");
                } else {
                    lcd.setCursor(0,0);
                    lcd.print("NORMAL HUMIDITY  ");
                    lcd.setCursor(0,1);
                    lcd.print(String(s.humidity) + "%  Temp:" + String(s.temperature) + "C");
                }
            }
        }

        vTaskDelay(pdMS_TO_TICKS(200));
    }
}
