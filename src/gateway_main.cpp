#include <Arduino.h>
#include <painlessMesh.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include "secrets.h"
#include "mesh_config.h"
#include <BlynkSimpleEsp32.h>

#define PIN_BUZZ    25
#define PIN_LED_G   26
#define PIN_LED_Y   33
#define PIN_LED_R   32
#define PIN_SILENCE 14

#define NUM_NODES        2
#define DOOR_WARN_MS     10000
#define DOOR_DANGER_MS   20000
#define TEMP_DANGER_MS   20000
#define OFFLINE_MS       20000
const float TMIN[NUM_NODES] = {2.0, -25.0};
const float TMAX[NUM_NODES] = {8.0, -10.0};

enum Status { SAFE = 0, WARNING = 1, DANGER = 2 };
const char *STATUS_NAME[] = {"SAFE", "WARNING", "DANGER"};

struct Msg { uint8_t id; float t; uint8_t d; };
struct NodeState {
  bool seen = false;
  float temp = 0;
  bool doorOpen = false, doorWarn = false, doorDanger = false;
  uint32_t lastSeen = 0, badSince = 0;
};

painlessMesh mesh;
LiquidCrystal_I2C lcd(0x27, 16, 2);

QueueHandle_t rxQ;
SemaphoreHandle_t mtx;
TimerHandle_t warnTimer[NUM_NODES], dangerTimer[NUM_NODES];
NodeState nodes[NUM_NODES];
Status gStatus = SAFE;
bool gSilenced = false;
int  gPendingEvent = -1;

void onReceive(uint32_t from, String &msg) {
  int id, d; float t;
  if (sscanf(msg.c_str(), "%d;%f;%d", &id, &t, &d) == 3 && id >= 1 && id <= NUM_NODES) {
    Msg m = {(uint8_t)(id - 1), t, (uint8_t)d};
    xQueueSend(rxQ, &m, 0);
  }
}

void warnCb(TimerHandle_t t) {
  int i = (int)(intptr_t)pvTimerGetTimerID(t);
  if (xSemaphoreTake(mtx, pdMS_TO_TICKS(50))) { nodes[i].doorWarn = true; xSemaphoreGive(mtx); }
}
void dangerCb(TimerHandle_t t) {
  int i = (int)(intptr_t)pvTimerGetTimerID(t);
  if (xSemaphoreTake(mtx, pdMS_TO_TICKS(50))) { nodes[i].doorDanger = true; xSemaphoreGive(mtx); }
}

void rxTask(void *p) {
  Msg m;
  for (;;) {
    if (xQueueReceive(rxQ, &m, portMAX_DELAY)) {
      Serial.printf("RX node %d: %.2f C, door %s\n", m.id + 1, m.t, m.d ? "OPEN" : "CLOSED");
      xSemaphoreTake(mtx, portMAX_DELAY);
      NodeState &n = nodes[m.id];
      bool wasOpen = n.doorOpen;
      n.seen = true; n.temp = m.t; n.doorOpen = m.d; n.lastSeen = millis();
      if (m.d && !wasOpen) { xTimerStart(warnTimer[m.id], 0); xTimerStart(dangerTimer[m.id], 0); }
      if (!m.d && wasOpen) {
        xTimerStop(warnTimer[m.id], 0); xTimerStop(dangerTimer[m.id], 0);
        n.doorWarn = false; n.doorDanger = false;
      }
      xSemaphoreGive(mtx);
    }
  }
}

void statusTask(void *p) {
  for (;;) {
    xSemaphoreTake(mtx, portMAX_DELAY);
    uint32_t now = millis();
    Status overall = SAFE;
    for (int i = 0; i < NUM_NODES; i++) {
      NodeState &n = nodes[i];
      if (!n.seen) continue;
      bool offline = (now - n.lastSeen) > OFFLINE_MS;
      bool fault = n.temp < -100;
      bool bad = fault || n.temp < TMIN[i] || n.temp > TMAX[i];
      if (bad) { if (n.badSince == 0) n.badSince = now; } else n.badSince = 0;
      bool tempDanger = bad && (now - n.badSince) > TEMP_DANGER_MS;

      Status s = SAFE;
      if (offline || bad || n.doorWarn) s = WARNING;
      if (n.doorDanger || tempDanger)   s = DANGER;
      if (s > overall) overall = s;
    }
    if (overall == SAFE) gSilenced = false;
    else if (overall > gStatus) { gSilenced = false; gPendingEvent = overall; }
    gStatus = overall;
    xSemaphoreGive(mtx);
    vTaskDelay(pdMS_TO_TICKS(200));
  }
}

void alarmTask(void *p) {
  int tick = 0;
  for (;;) {
    if (digitalRead(PIN_SILENCE) == LOW) {
      xSemaphoreTake(mtx, portMAX_DELAY); gSilenced = true; xSemaphoreGive(mtx);
    }
    xSemaphoreTake(mtx, portMAX_DELAY);
    Status s = gStatus; bool sil = gSilenced;
    xSemaphoreGive(mtx);

    digitalWrite(PIN_LED_G, s == SAFE);
    digitalWrite(PIN_LED_Y, s == WARNING);
    digitalWrite(PIN_LED_R, s == DANGER);

    bool buzz = false;
    if (!sil) {
      if (s == DANGER)  buzz = (tick % 2 == 0);
      if (s == WARNING) buzz = (tick % 20 < 2);
    }
    digitalWrite(PIN_BUZZ, buzz);
    tick++;
    vTaskDelay(pdMS_TO_TICKS(100));
  }
}

void fmtTemp(char *out, const NodeState &n) {
  if (!n.seen) strcpy(out, " --.-");
  else snprintf(out, 8, "%5.1f", n.temp);
}
char doorChar(const NodeState &n) { return !n.seen ? '-' : (n.doorOpen ? 'O' : 'C'); }

void displayTask(void *p) {
  char l0[20], l1[20], t0[8], t1[8];
  for (;;) {
    xSemaphoreTake(mtx, portMAX_DELAY);
    fmtTemp(t0, nodes[0]); fmtTemp(t1, nodes[1]);
    char d0 = doorChar(nodes[0]), d1 = doorChar(nodes[1]);
    Status s = gStatus; bool sil = gSilenced;
    xSemaphoreGive(mtx);

    snprintf(l0, sizeof(l0), "F:%s Z:%s ", t0, t1);
    snprintf(l1, sizeof(l1), "%-7s F%c Z%c %c ", STATUS_NAME[s], d0, d1, sil ? 'M' : ' ');
    lcd.setCursor(0, 0); lcd.print(l0);
    lcd.setCursor(0, 1); lcd.print(l1);
    vTaskDelay(pdMS_TO_TICKS(500));
  }
}

BLYNK_WRITE(V5) {
  if (param.asInt() == 1) {
    xSemaphoreTake(mtx, portMAX_DELAY); gSilenced = true; xSemaphoreGive(mtx);
  }
}

void blynkTask(void *p) {
  Blynk.config(BLYNK_AUTH_TOKEN);
  uint32_t lastSend = 0, lastTry = 0;
  bool tried = false;
  for (;;) {
    if (WiFi.status() == WL_CONNECTED) {
      if (!Blynk.connected()) {
        if (!tried || millis() - lastTry > 10000) {
          tried = true; lastTry = millis();
          Blynk.connect(5000);
        }
      } else {
        Blynk.run();
        if (millis() - lastSend > 2000) {
          lastSend = millis();
          xSemaphoreTake(mtx, portMAX_DELAY);
          NodeState a = nodes[0], b = nodes[1];
          Status s = gStatus;
          int ev = gPendingEvent; gPendingEvent = -1;
          xSemaphoreGive(mtx);

          if (a.seen) { Blynk.virtualWrite(V0, a.temp); Blynk.virtualWrite(V1, a.doorOpen ? 1 : 0); }
          if (b.seen) { Blynk.virtualWrite(V2, b.temp); Blynk.virtualWrite(V3, b.doorOpen ? 1 : 0); }
          Blynk.virtualWrite(V4, STATUS_NAME[s]);
          if (ev == WARNING) Blynk.logEvent("warning", "Warning: please check the fridge/freezer");
          if (ev == DANGER)  Blynk.logEvent("danger",  "DANGER: check the fridge/freezer now!");
        }
      }
    }
    vTaskDelay(pdMS_TO_TICKS(50));
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_BUZZ, OUTPUT);
  pinMode(PIN_LED_G, OUTPUT); pinMode(PIN_LED_Y, OUTPUT); pinMode(PIN_LED_R, OUTPUT);
  pinMode(PIN_SILENCE, INPUT_PULLUP);
  lcd.init(); lcd.backlight(); lcd.print("Cold-Chain boot");

  rxQ = xQueueCreate(10, sizeof(Msg));
  mtx = xSemaphoreCreateMutex();
  for (int i = 0; i < NUM_NODES; i++) {
    warnTimer[i]   = xTimerCreate("warn",   pdMS_TO_TICKS(DOOR_WARN_MS),   pdFALSE, (void *)(intptr_t)i, warnCb);
    dangerTimer[i] = xTimerCreate("danger", pdMS_TO_TICKS(DOOR_DANGER_MS), pdFALSE, (void *)(intptr_t)i, dangerCb);
  }

  mesh.setDebugMsgTypes(ERROR | STARTUP);
  mesh.init(MESH_PREFIX, MESH_PASSWORD, MESH_PORT, WIFI_AP_STA, MESH_CHANNEL);
  mesh.onReceive(&onReceive);
  mesh.stationManual(WIFI_SSID, WIFI_PASSWORD);
  mesh.setHostname("coldchain-gw");
  mesh.setRoot(true);
  mesh.setContainsRoot(true);

  xTaskCreatePinnedToCore(rxTask,      "rx",      4096, NULL, 3, NULL, 1);
  xTaskCreatePinnedToCore(statusTask,  "status",  4096, NULL, 3, NULL, 1);
  xTaskCreatePinnedToCore(alarmTask,   "alarm",   4096, NULL, 2, NULL, 1);
  xTaskCreatePinnedToCore(displayTask, "display", 4096, NULL, 1, NULL, 1);
  xTaskCreatePinnedToCore(blynkTask,   "blynk",   8192, NULL, 1, NULL, 0);
}

void loop() {
  mesh.update();
}
