#include "temp_humi_monitor.h"

DHT20 dht20;
LiquidCrystal_I2C lcd(0x21, 16, 2); // 33 decimal = 0x21 hex

#define DELAY_TIME 5000

void temp_humi_monitor(void *pvParameters){

    Wire.begin(11, 12);
    Serial.begin(115200);
    dht20.begin();

    while (1){
        
        dht20.read();

        float temperature = dht20.getTemperature();
        float humidity = dht20.getHumidity();

        // Check error
        if (isnan(temperature) || isnan(humidity)) {
            Serial.println("Failed to read from DHT20 sensor!");
            
            glob_temperature = -1;
            glob_humidity = -1;

            vTaskDelay(pdMS_TO_TICKS(DELAY_TIME));
            continue;
        }

        // Update global variables
        glob_temperature = temperature;
        glob_humidity = humidity;

        // Serial output
        Serial.print("Humidity: ");
        Serial.print(humidity);
        Serial.print("%  Temperature: ");
        Serial.print(temperature);
        Serial.println("°C");
        
        vTaskDelay(pdMS_TO_TICKS(DELAY_TIME));
    }
}