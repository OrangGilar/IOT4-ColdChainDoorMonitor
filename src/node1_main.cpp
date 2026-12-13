#include <Arduino.h>
#include "mesh_config.h"

#define NODE_ID 1

QueueHandle_t tempQ;
QueueHandle_t doorQ;

float gTemp = -127.0;
bool gDoorOpen = false;

void setup() {
  Serial.begin(115200);
  pinMode(PIN_DOOR, INPUT_PULLUP);

  tempQ = xQueueCreate(5, sizeof(float));
  doorQ = xQueueCreate(5, sizeof(bool));

  Serial.printf("Sensor node %d initialized\n", NODE_ID);
}

void loop() {
}
