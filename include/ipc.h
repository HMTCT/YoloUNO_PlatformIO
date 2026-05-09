#ifndef __IPC_H__
#define __IPC_H__

#include <Arduino.h>
#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"
#include "freertos/event_groups.h"
#include "freertos/semphr.h"

// Sensor data courier structure
typedef struct {
    float temperature;
    float humidity;
    float ai_result;
    uint32_t seq;
} SensorData_t;

// Event bits for humidity classification
#define HUMIDITY_NORMAL_BIT   (1 << 0)
#define HUMIDITY_WARNING_BIT  (1 << 1)
#define HUMIDITY_CRITICAL_BIT (1 << 2)

// Task active bits
#define TASK1_ACTIVE_BIT (1 << 3)
#define TASK2_ACTIVE_BIT (1 << 4)

// Task active accessors
void ipc_setTaskActive(int taskId, bool active);
bool ipc_isTaskActive(int taskId);

// WiFi / Internet helpers
void ipc_setAPCredentials(const char* ap_ssid, const char* ap_pass);
void ipc_getAPCredentials(String &out_ssid, String &out_pass);
void ipc_setSTA(const char* sta_ssid, const char* sta_pass);
void ipc_getSTA(String &out_ssid, String &out_pass);
void ipc_setWifiConnected(bool connected);
bool ipc_isWifiConnected();

// Access to the binary semaphore that signals internet connectivity
SemaphoreHandle_t ipc_getInternetSemaphore();

// Initialize IPC primitives (queues, semaphores, event groups)
void ipc_init();

// Queue accessors
QueueHandle_t ipc_getSensorQueue();
bool ipc_sendSensorData(const SensorData_t *data, TickType_t ticksToWait);
bool ipc_receiveSensorData(SensorData_t *out, TickType_t ticksToWait);

// Last known copy access (thread-safe)
SensorData_t ipc_getLastSensorData();

// Event group accessor
EventGroupHandle_t ipc_getSensorEventGroup();

// Binary semaphore used to notify NeoPixel that new humidity data is available
SemaphoreHandle_t ipc_getHumiditySemaphore();

#endif
