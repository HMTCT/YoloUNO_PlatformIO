#include "mainserver.h"
#include "web_ui.h"
#include <WiFi.h>
#include <WebServer.h>
#include "ipc.h"

bool isAPMode = true;

WebServer server(80);

unsigned long connect_start_ms = 0;
bool connecting = false;

String mainPage()
{
	SensorData_t s = ipc_getLastSensorData();
	float temperature = s.temperature;
	float humidity = s.humidity;
	String led1 = ipc_isTaskActive(1) ? "ON" : "OFF";
	String led2 = ipc_isTaskActive(2) ? "ON" : "OFF";

  	return mainPageUI(led1, led2, temperature, humidity);
}

String settingsPage()
{
  	return settingsPageUI();
}

// ========== Handlers ==========
void handleRoot() { server.send(200, "text/html", mainPage()); }

void handleToggle()
{
  	int led = server.arg("led").toInt();
	if (led == 1)
	{
	bool cur = ipc_isTaskActive(1);
	ipc_setTaskActive(1, !cur);
	Serial.println("Toggled LED1 task active state");
	}
	else if (led == 2)
	{
	bool cur = ipc_isTaskActive(2);
	ipc_setTaskActive(2, !cur);
	Serial.println("Toggled LED2 task active state");
	}
	server.send(200, "application/json",
		"{\"led1\":\"" + String(ipc_isTaskActive(1) ? "ON" : "OFF") +
		    "\",\"led2\":\"" + String(ipc_isTaskActive(2) ? "ON" : "OFF") + "\"}");
}

void handleSensors()
{
	SensorData_t s = ipc_getLastSensorData();
	String json = "{\"temp\":" + String(s.temperature) + ",\"hum\":" + String(s.humidity) + "}";
	server.send(200, "application/json", json);
}

void handleSettings() { server.send(200, "text/html", settingsPage()); }

void handleConnect()
{
	ipc_setSTA(server.arg("ssid").c_str(), server.arg("pass").c_str());
	server.send(200, "text/plain", "Connecting....");
	isAPMode = false;
	connecting = true;
	connect_start_ms = millis();
	connectToWiFi();
}

// ========== WiFi ==========
void setupServer()
{
	server.on("/", HTTP_GET, handleRoot);
	server.on("/toggle", HTTP_GET, handleToggle);
	server.on("/sensors", HTTP_GET, handleSensors);
	server.on("/settings", HTTP_GET, handleSettings);
	server.on("/connect", HTTP_GET, handleConnect);
	server.begin();
}

void startAP()
{
	WiFi.mode(WIFI_AP);
	String ap_s, ap_p;
	ipc_getAPCredentials(ap_s, ap_p);
	WiFi.softAP(ap_s.c_str(), ap_p.c_str());
	Serial.print("AP IP address: ");
	Serial.println(WiFi.softAPIP());
	isAPMode = true;
	connecting = false;
}

void connectToWiFi()
{
	WiFi.mode(WIFI_STA);
	String sta_s, sta_p;
	ipc_getSTA(sta_s, sta_p);
	if (sta_p.isEmpty()) {
		WiFi.begin(sta_s.c_str());
	} else {
		WiFi.begin(sta_s.c_str(), sta_p.c_str());
	}
	Serial.print("Connecting to: ");
	Serial.print(sta_s.c_str());

	Serial.print(" Password: ");
	Serial.print(sta_p.c_str());
}

// ========== Main task ==========
void main_server_task(void *pvParameters)
{
  	pinMode(BOOT_PIN, INPUT_PULLUP);

	startAP();
	setupServer();

	while (1)
	{
		server.handleClient();

		// BOOT Button to switch to AP Mode
		if (digitalRead(BOOT_PIN) == LOW)
		{
			vTaskDelay(100);
			if (digitalRead(BOOT_PIN) == LOW)
			{
				if (!isAPMode)
				{
					startAP();
					setupServer();
				}
			}
		}

		// STA Mode
		if (connecting)
		{
			if (WiFi.status() == WL_CONNECTED)
			{
				Serial.print("STA IP address: ");
				Serial.println(WiFi.localIP());
				ipc_setWifiConnected(true);

				xSemaphoreGive(ipc_getInternetSemaphore());

				isAPMode = false;
				connecting = false;
			}
			else if (millis() - connect_start_ms > 10000)
			{ // timeout 10s
				Serial.println("WiFi connect failed! Back to AP.");
				startAP();
				setupServer();
				connecting = false;
				ipc_setWifiConnected(false);
			}
		}

		vTaskDelay(20); // avoid watchdog reset
	}
}