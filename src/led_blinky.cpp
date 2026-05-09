#include "led_blinky.h"
#include "ipc.h"

#define BLINK_DELAY 1000

// LED blinking task that reacts to temperature using the IPC layer.
// Behavior:
// - Waits (with timeout) for new sensor data signaled by the humidity semaphore.
// - Reads the latest SensorData (from the IPC queue or last-known copy) and
//   selects a blink pattern based on temperature ranges.
// Temperature -> blink mapping (at least 3 behaviors):
// - t < 25.0C  : slow blink (normal)
// - 25.0 <= t < 30.0C : medium blink (warm)
// - t >= 30.0C : rapid attention double-blink (hot)

void led_blinky(void *pvParameters){
	pinMode(LED_GPIO, OUTPUT);

	const TickType_t xWaitTicks = pdMS_TO_TICKS(2000); // max wait for new data

	while(1) {
		if (!ipc_isTaskActive(1))
		{
			// If task is not active, just sleep and check again later
			vTaskDelay(pdMS_TO_TICKS(500));
			continue;
		}

		// Wait for sensor semaphore (humidity semaphore used as a generic "new data" notifier)
		if (ipc_getHumiditySemaphore() != NULL) {
			xSemaphoreTake(ipc_getHumiditySemaphore(), xWaitTicks);
		}

		// Try to get the freshest sensor data; fall back to last known copy.
		SensorData_t s;
		if (!ipc_receiveSensorData(&s, 0)) {
			s = ipc_getLastSensorData();
		}

		float t = s.temperature;

		if (isnan(t) || t == -1.0f) {
			// Sensor error or invalid reading: fast heartbeat to indicate problem
			digitalWrite(LED_GPIO, HIGH);
			vTaskDelay(pdMS_TO_TICKS(150));
			digitalWrite(LED_GPIO, LOW);
			vTaskDelay(pdMS_TO_TICKS(150));
			continue;
		}

		if (t < 25.0f) {
			// Normal: calm slow blink (1s on, 1s off)
			digitalWrite(LED_GPIO, HIGH);
			vTaskDelay(pdMS_TO_TICKS(1000));
			digitalWrite(LED_GPIO, LOW);
			vTaskDelay(pdMS_TO_TICKS(1000));
		}
		else if (t < 30.0f) {
			// Warm: faster blink (0.5s on, 0.5s off)
			digitalWrite(LED_GPIO, HIGH);
			vTaskDelay(pdMS_TO_TICKS(500));
			digitalWrite(LED_GPIO, LOW);
			vTaskDelay(pdMS_TO_TICKS(500));
		}
		else {
			// Hot: rapid double-blink to draw attention: (2x 100ms on, 100ms off), pause 800ms
			for (int i = 0; i < 2; ++i) {
				digitalWrite(LED_GPIO, HIGH);
				vTaskDelay(pdMS_TO_TICKS(100));
				digitalWrite(LED_GPIO, LOW);
				vTaskDelay(pdMS_TO_TICKS(100));
			}
			vTaskDelay(pdMS_TO_TICKS(800));
		}
	}
}