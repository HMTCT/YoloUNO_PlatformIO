#include "neo_blinky.h"
#include "global.h"

#define BRIGHTNESS 50
#define DELAY_MS 500

void neo_blinky(void *pvParameters){

    Adafruit_NeoPixel strip(LED_COUNT, NEO_PIN, NEO_GRB + NEO_KHZ800);
    
    strip.begin();
    strip.setBrightness(BRIGHTNESS);
    strip.clear();
    strip.show();

    while(1) {
        if (!glob_task2_active) {
			// If not active, just yield CPU
            vTaskDelay(pdMS_TO_TICKS(100));
			continue;
        }

        // RED
        for(int i = 0; i < LED_COUNT; i++){
            strip.setPixelColor(i, strip.Color(255, 0, 0));
        }
        strip.show();
        vTaskDelay(pdMS_TO_TICKS(DELAY_MS));

        // GREEN
        for(int i = 0; i < LED_COUNT; i++){
            strip.setPixelColor(i, strip.Color(0, 255, 0));
        }
        strip.show();
        vTaskDelay(pdMS_TO_TICKS(DELAY_MS));

        // BLUE
        for(int i = 0; i < LED_COUNT; i++){
            strip.setPixelColor(i, strip.Color(0, 0, 255));
        }
        strip.show();
        vTaskDelay(pdMS_TO_TICKS(DELAY_MS));

        // WHITE
        for(int i = 0; i < LED_COUNT; i++){
            strip.setPixelColor(i, strip.Color(255, 255, 255));
        }
        strip.show();
        vTaskDelay(pdMS_TO_TICKS(DELAY_MS));

        // OFF
        strip.clear();
        strip.show();
        vTaskDelay(pdMS_TO_TICKS(DELAY_MS));

        // FADE EFFECT (Red fade in/out)
        for(int brightness = 0; brightness <= 255; brightness += 5){
            for(int i = 0; i < LED_COUNT; i++){
                strip.setPixelColor(i, strip.Color(brightness, 0, 0));
            }
            strip.show();
            vTaskDelay(pdMS_TO_TICKS(20));
        }

        for(int brightness = 255; brightness >= 0; brightness -= 5){
            for(int i = 0; i < LED_COUNT; i++){
                strip.setPixelColor(i, strip.Color(brightness, 0, 0));
            }
            strip.show();
            vTaskDelay(pdMS_TO_TICKS(20));
        }
    }
}