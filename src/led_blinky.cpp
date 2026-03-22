#include "led_blinky.h"

#define BLINK_DELAY 1000

void led_blinky(void *pvParameters){
    pinMode(LED_GPIO, OUTPUT);
  
	while(1) {                        
		if (!glob_task1_active) {
			// If not active, just yield CPU
            vTaskDelay(pdMS_TO_TICKS(100));
			continue;

        }
		digitalWrite(LED_GPIO, HIGH);  // turn the LED ON
		vTaskDelay(pdMS_TO_TICKS(BLINK_DELAY));
		digitalWrite(LED_GPIO, LOW);  // turn the LED OFF
		vTaskDelay(pdMS_TO_TICKS(BLINK_DELAY));
	}
}