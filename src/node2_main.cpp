#include <Arduino.h>
#include <painlessMesh.h>
#include <OneWire.h>
#include <DallasTemperature.h>
#include "mesh_config.h"

#define NODE_ID 2

painlessMesh mesh;
OneWire oneWire(PIN_TEMP);
DallasTemperature sensors(&oneWire);

QueueHandle_t tempQ;
QueueHandle_t doorQ;
TimerHandle_t sendTimer;
volatile bool sendDue = false;

float gTemp = -127.0;
bool gDoorOpen = false;
bool tempSampled = false;

void sendTimerCb(TimerHandle_t t) {
  sendDue = true;
}

void tempTask(void *p) {
  for (;;) {
    sensors.requestTemperatures();
    float t = sensors.getTempCByIndex(0);
    if (t <= -100.0f) {
      sensors.begin();
    }
    xQueueSend(tempQ, &t, 0);
    vTaskDelay(pdMS_TO_TICKS(TEMP_READ_PERIOD_MS));
  }
}

void doorTask(void *p) {
  bool stable = (digitalRead(PIN_DOOR) == HIGH);
  xQueueSend(doorQ, &stable, 0);
  int count = 0;
  for (;;) {
    bool raw = (digitalRead(PIN_DOOR) == HIGH);
    if (raw != stable) {
      if (++count >= 3) {
        stable = raw;
        count = 0;
        xQueueSend(doorQ, &stable, 0);
      }
    } else {
      count = 0;
    }
    vTaskDelay(pdMS_TO_TICKS(DOOR_DEBOUNCE_MS));
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_DOOR, INPUT_PULLUP);
  sensors.begin();

  mesh.setDebugMsgTypes(ERROR | STARTUP);
  mesh.init(MESH_PREFIX, MESH_PASSWORD, MESH_PORT, WIFI_AP_STA, MESH_CHANNEL);
  mesh.setContainsRoot(true);

  tempQ = xQueueCreate(5, sizeof(float));
  doorQ = xQueueCreate(5, sizeof(bool));
  sendTimer = xTimerCreate("send", pdMS_TO_TICKS(SEND_PERIOD_MS), pdTRUE, 0, sendTimerCb);
  xTimerStart(sendTimer, 0);

  xTaskCreatePinnedToCore(tempTask, "temp", 4096, NULL, 2, NULL, 0);
  xTaskCreatePinnedToCore(doorTask, "door", 4096, NULL, 2, NULL, 0);
  Serial.printf("Sensor node %d started\n", NODE_ID);
}

void loop() {
  mesh.update();

  float t;
  bool d;
  bool changed = false;
  while (xQueueReceive(tempQ, &t, 0)) {
    gTemp = t;
    tempSampled = true;
  }
  while (xQueueReceive(doorQ, &d, 0)) {
    gDoorOpen = d;
    changed = true;
  }

  bool due = sendDue;
  if (due) {
    sendDue = false;
  }

  if (tempSampled && (due || changed)) {
    char buf[32];
    snprintf(buf, sizeof(buf), "%d;%.2f;%d", NODE_ID, gTemp, gDoorOpen ? 1 : 0);
    mesh.sendBroadcast(String(buf));
    Serial.printf("TX: %s\n", buf);
  }
}
