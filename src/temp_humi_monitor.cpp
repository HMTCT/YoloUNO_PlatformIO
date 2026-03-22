#include "temp_humi_monitor.h"

DHT20 dht20;

// ====== Configuration ======
#define I2C_SDA_PIN 11
#define I2C_SCL_PIN 12
#define SERIAL_BAUD 115200
#define TASK_DELAY_MS 5000
#define INVALID_VALUE -1.0f

void temp_humi_monitor(void *pvParameters){

    Wire.begin(I2C_SDA_PIN, I2C_SCL_PIN);
    Serial.begin(SERIAL_BAUD);
    dht20.begin();

    while (1){
        
        dht20.read();

        float temperature = dht20.getTemperature();
        float humidity = dht20.getHumidity();

        // Check error
        if (isnan(temperature) || isnan(humidity)) {
            Serial.println("Failed to read from DHT20 sensor!");
            
            glob_temperature = INVALID_VALUE;
            glob_humidity = INVALID_VALUE;

            vTaskDelay(pdMS_TO_TICKS(TASK_DELAY_MS));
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
        
        vTaskDelay(pdMS_TO_TICKS(TASK_DELAY_MS));
    }
}