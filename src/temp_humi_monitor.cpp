#include "temp_humi_monitor.h"
#include "ipc.h"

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

            // Send invalid values through IPC so consumers know there's an error
            SensorData_t s_err;
            s_err.temperature = INVALID_VALUE;
            s_err.humidity = INVALID_VALUE;
            s_err.seq = 0;
            ipc_sendSensorData(&s_err, 0);

            vTaskDelay(pdMS_TO_TICKS(TASK_DELAY_MS));
            continue;
        }

        // Prepare sensor data and send via IPC instead of writing globals
        SensorData_t s;
        s.temperature = temperature;
        s.humidity = humidity;
        static uint32_t seq = 0;
        s.seq = ++seq;

        ipc_sendSensorData(&s, 0);

        // Update humidity classification event bits
        EventGroupHandle_t eg = ipc_getSensorEventGroup();
        if (eg != NULL) {
            xEventGroupClearBits(eg, HUMIDITY_NORMAL_BIT | HUMIDITY_WARNING_BIT | HUMIDITY_CRITICAL_BIT);
            if (humidity < 50.0f) {
                xEventGroupSetBits(eg, HUMIDITY_NORMAL_BIT);
            } else if (humidity < 70.0f) {
                xEventGroupSetBits(eg, HUMIDITY_WARNING_BIT);
            } else {
                xEventGroupSetBits(eg, HUMIDITY_CRITICAL_BIT);
            }
        }

        // Give semaphore so NeoPixel / LCD tasks know new humidity is available
        if (ipc_getHumiditySemaphore() != NULL) {
            xSemaphoreGive(ipc_getHumiditySemaphore());
        }

        // Serial output
        Serial.print("Humidity: ");
        Serial.print(humidity);
        Serial.print("%  Temperature: ");
        Serial.print(temperature);
        Serial.println("°C");

        vTaskDelay(pdMS_TO_TICKS(TASK_DELAY_MS));
    }
}