#include "ipc.h"

static QueueHandle_t xSensorQueue = NULL;
static EventGroupHandle_t xSensorEventGroup = NULL;
static SemaphoreHandle_t xHumiditySemaphore = NULL;

// Internet semaphore and WiFi credentials
static SemaphoreHandle_t xInternetSemaphore = NULL;
static String ap_ssid = "ESP32-YOUR NETWORK HERE!!!";
static String ap_pass = "12345678";
static String sta_ssid = "";
static String sta_pass = "";
static bool wifi_connected = false;

// Keep a last-known copy to avoid globals accessed everywhere
static SensorData_t lastSensorData = {0};

void ipc_init()
{
    if (xSensorQueue == NULL)
        xSensorQueue = xQueueCreate(4, sizeof(SensorData_t));
    if (xSensorEventGroup == NULL)
        xSensorEventGroup = xEventGroupCreate();
    if (xHumiditySemaphore == NULL)
        xHumiditySemaphore = xSemaphoreCreateBinary();
    if (xInternetSemaphore == NULL)
        xInternetSemaphore = xSemaphoreCreateBinary();

    ipc_setTaskActive(1, true); // default active
    ipc_setTaskActive(2, true); // default active
}

QueueHandle_t ipc_getSensorQueue() {
    return xSensorQueue;
}
EventGroupHandle_t ipc_getSensorEventGroup() {
    return xSensorEventGroup;
}
SemaphoreHandle_t ipc_getHumiditySemaphore() {
    return xHumiditySemaphore;
}
SemaphoreHandle_t ipc_getInternetSemaphore() {
    return xInternetSemaphore;
}

bool ipc_sendSensorData(const SensorData_t *data, TickType_t ticksToWait)
{
    if (data == NULL || xSensorQueue == NULL)
        return false;
    // keep last copy
    lastSensorData = *data;
    return xQueueSend(xSensorQueue, data, ticksToWait) == pdTRUE;
}

bool ipc_receiveSensorData(SensorData_t *out, TickType_t ticksToWait)
{
    if (out == NULL || xSensorQueue == NULL)
        return false;
    return xQueueReceive(xSensorQueue, out, ticksToWait) == pdTRUE;
}

SensorData_t ipc_getLastSensorData()
{
    return lastSensorData;
}

void ipc_setAPCredentials(const char *ap_ssid_in, const char *ap_pass_in)
{
    if (ap_ssid_in)
        ap_ssid = String(ap_ssid_in);
    if (ap_pass_in)
        ap_pass = String(ap_pass_in);
}

void ipc_getAPCredentials(String &out_ssid, String &out_pass)
{
    out_ssid = ap_ssid;
    out_pass = ap_pass;
}

void ipc_setSTA(const char *sta_ssid_in, const char *sta_pass_in)
{
    if (sta_ssid_in)
        sta_ssid = String(sta_ssid_in);
    if (sta_pass_in)
        sta_pass = String(sta_pass_in);
}

void ipc_getSTA(String &out_ssid, String &out_pass)
{
    out_ssid = sta_ssid;
    out_pass = sta_pass;
}

void ipc_setWifiConnected(bool connected)
{
    wifi_connected = connected;
}

bool ipc_isWifiConnected() {
    return wifi_connected;
}

void ipc_setTaskActive(int taskId, bool active)
{
    if (xSensorEventGroup == NULL)
        return;
    EventBits_t bit = 0;
    if (taskId == 1)
        bit = TASK1_ACTIVE_BIT;
    else if (taskId == 2)
        bit = TASK2_ACTIVE_BIT;
    if (bit == 0)
        return;
    if (active)
        xEventGroupSetBits(xSensorEventGroup, bit);
    else
        xEventGroupClearBits(xSensorEventGroup, bit);
}

bool ipc_isTaskActive(int taskId)
{
    if (xSensorEventGroup == NULL)
        return true; // default active
    EventBits_t bit = 0;
    if (taskId == 1)
        bit = TASK1_ACTIVE_BIT;
    else if (taskId == 2)
        bit = TASK2_ACTIVE_BIT;
    if (bit == 0)
        return true;
    EventBits_t bits = xEventGroupGetBits(xSensorEventGroup);
    return (bits & bit) != 0;
}
