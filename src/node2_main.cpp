#include <Arduino.h>
#include <OneWire.h>
#include <DallasTemperature.h>
#include "mesh_config.h"

#define NODE_ID 2

OneWire oneWire(PIN_TEMP);
DallasTemperature sensors(&oneWire);

QueueHandle_t tempQ;
QueueHandle_t doorQ;

float gTemp = -127.0;
bool gDoorOpen = false;

void tempTask(void *p) {
  for (;;) {
    sensors.requestTemperatures();
    float t = sensors.getTempCByIndex(0);
    xQueueSend(tempQ, &t, 0);
    vTaskDelay(pdMS_TO_TICKS(2000));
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
    vTaskDelay(pdMS_TO_TICKS(30));
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_DOOR, INPUT_PULLUP);
  sensors.begin();

  tempQ = xQueueCreate(5, sizeof(float));
  doorQ = xQueueCreate(5, sizeof(bool));

  xTaskCreatePinnedToCore(tempTask, "temp", 4096, NULL, 2, NULL, 0);
  xTaskCreatePinnedToCore(doorTask, "door", 4096, NULL, 2, NULL, 0);
  Serial.printf("Sensor node %d started\n", NODE_ID);
}

void loop() {
  float t;
  bool d;
  while (xQueueReceive(tempQ, &t, 0)) gTemp = t;
  while (xQueueReceive(doorQ, &d, 0)) gDoorOpen = d;
}
