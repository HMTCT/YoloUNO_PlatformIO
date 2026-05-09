#include "neo_blinky.h"
#include "ipc.h"

#define BRIGHTNESS 50
#define DELAY_MS 500
#define TIMEOUT_MS 2000

void neo_blinky(void *pvParameters){

    Adafruit_NeoPixel strip(LED_COUNT, NEO_PIN, NEO_GRB + NEO_KHZ800);

    strip.begin();
    strip.setBrightness(BRIGHTNESS);
    strip.clear();
    strip.show();

    while(1) {
        if (!ipc_isTaskActive(2))
        {
            // Clear LEDs if task is not active
            strip.clear();
            strip.show();

            // If task is not active, just sleep and check again later
            vTaskDelay(pdMS_TO_TICKS(500));
            continue;
        }

        // Wait for humidity update semaphore. This blocks until the sensor
        // task gives the semaphore (new data) or times out.
        if (ipc_getHumiditySemaphore() != NULL) {
            if (xSemaphoreTake(ipc_getHumiditySemaphore(), pdMS_TO_TICKS(TIMEOUT_MS)) == pdTRUE) {
                // Prefer to receive a full sensor item from the queue if available
                SensorData_t s;
                if (ipc_receiveSensorData(&s, 0)) {
                    // Map humidity to colors (example mapping):
                    // - humidity < 50%  -> GREEN (normal)
                    // - 50% <= h < 70%   -> YELLOW (warning)
                    // - humidity >= 70%  -> RED (critical)
                    uint8_t r = 0, g = 0, b = 0;
                    if (s.humidity < 50.0f) {
                        r = 0; g = 150; b = 0; // green
                    }
                    else if (s.humidity < 70.0f) {
                        r = 200; g = 150; b = 0; // yellowish
                    }
                    else {
                        r = 200; g = 0; b = 0; // red
                    }

                    for (int i = 0; i < LED_COUNT; ++i) {
                        strip.setPixelColor(i, strip.Color(r, g, b));
                    }
                    strip.show();
                }
            }
        }
    }
}