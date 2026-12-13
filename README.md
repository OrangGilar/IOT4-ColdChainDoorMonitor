# IOT4-ColdChainDoorMonitor

Group 4 members:
- Yohana Indah Nathania Br Sihotang (2406368946)
- Nayla Pramesti Adhina (2406368901)
- Rafael Raditya Setyono (2406369040)
- Muhammad Naufal Gilardino (2406450434)
- Raul Fadila Bagus Sumaryada (2406450466)


## 1. Introduction

### 1.1 Background
Many people keep food, medicine, and lab samples in refrigerators, freezers, and cooler boxes. These items must stay in a safe temperature range; if the temperature becomes too high or too low, they can spoil or lose their quality.

Market traders who use cooler boxes and people who cook regularly at home face this problem every day. They often do not know the real temperature inside their storage or notice when a door is left open, discovering spoiled and foul-smelling goods only after financial loss and food safety risks have already occurred. Checking temperatures manually is rare and easy to forget, especially at night or during busy hours, while commercial monitoring systems are expensive and difficult for everyday users.

### 1.1 Proposed Solution
We propose the **Cold-Chain Temperature and Door Monitor**, a low-cost system built with three ESP32 DevKit boards. Two boards act as sensor nodes: 
- Sensor Node 1 monitors a fridge (safe range `2.0 °C` to `8.0 °C`).
- Sensor Node 2 monitors a freezer or cooler box (safe range `-25.0 °C` to `-10.0 °C`).

Each sensor node measures the temperature with a DS18B20 probe and checks the door state with a magnetic reed switch, then sends its readings to the third ESP32 (gateway) through a `painlessMesh` network.

The gateway receives the data and determines the system status (`SAFE`, `WARNING`, or `DANGER`). It displays both temperatures, door states, and the overall status on a 16x2 I2C LCD, turns on a green, yellow, or red LED, and sounds an active buzzer. Using FreeRTOS software timers, the status escalates from `WARNING` to `DANGER` when a door stays open too long or the temperature remains out of the safe range, and a `WARNING` is also raised if a sensor node stops sending data for 20 seconds. The user can silence the alarm with a single push button on the gateway.


### 1.3 Lab Modules
| Lab Module | How It Is Used | In the Code |
| :--- | :--- | :--- |
| **1** | Tasks run on both ESP32 cores: `blynkTask` on Core 0, and `rxTask`, `statusTask`, `alarmTask`, `displayTask` on Core 1. | `xTaskCreatePinnedToCore()` |
| **2** | Five tasks with priorities (`rx` 3, `status` 3, `alarm` 2, `display` 1, `blynk` 1) scheduled with `vTaskDelay()` or queue blocking. | `rxTask`, `statusTask`, `alarmTask`, `displayTask`, `blynkTask` |
| **3** | Queue `rxQ` (10 items) transfers parsed packets from the mesh `onReceive()` callback to `rxTask`. | `xQueueCreate()`, `xQueueSend()`, `xQueueReceive()` |
| **4** | Mutex `mtx` protects shared node data, overall status, pending event, and silence flag. | `xSemaphoreCreateMutex()`, `xSemaphoreTake()`, `xSemaphoreGive()` |
| **5** | Two one-shot timers per node: `10 s` for `WARNING` and `20 s` for `DANGER` when a door stays open. | `xTimerCreate()`, `xTimerStart()`, `xTimerStop()` |
| **7** | Gateway connects to the 2.4 GHz WiFi network (WiFi portion used). | `mesh.stationManual()` |
| **9** | Mobile app displays readings and status, sends push notifications, and provides a silence button. | `Blynk.virtualWrite()`, `Blynk.logEvent()`, `BLYNK_WRITE(V5)` |
| **10** | Sensor nodes broadcast readings to the gateway over `painlessMesh`. | `mesh.init()`, `sendBroadcast()`, `onReceive()` |


## 2. Implementation

### 2.1 Hardware Design and Pinout
| Component | Qty | Used For / Pin |
| :--- | :---: | :--- |
| **ESP32 DevKit** | 3 | Sensor Node 1 (Breadboard 1), Sensor Node 2 (Breadboard 2), Gateway (Breadboard 3) |
| **DS18B20 waterproof probe** | 2 | Sensor nodes: data on `GPIO4` (with `VCC` to `3V3`, `GND` to `GND`) |
| **4.7 kΩ resistor** | 2 | Sensor nodes: pull-up between `GPIO4` (data) and `3.3 V` |
| **Reed switch and magnet** | 2 | Sensor nodes: `GPIO27` (`INPUT_PULLUP`) and `GND` (`HIGH` = open, `LOW` = closed) |
| **16x2 LCD with I2C module** | 1 | Gateway: `SDA` `GPIO21`, `SCL` `GPIO22`, `VCC` `VIN (5 V)`, `GND` (I2C address `0x27`) |
| **Active buzzer** | 1 | Gateway: `GPIO25` and `GND` |
| **LED (green, yellow, red)** | 3 | Gateway: `GPIO26` (green), `GPIO33` (yellow), `GPIO32` (red) |
| **220 Ω resistor** | 3 | Gateway: one in series with each LED |
| **Push button (silence)** | 1 | Gateway: `GPIO14` (`INPUT_PULLUP`) and `GND` |
| **Breadboard** | 3 | One for each ESP32 board |



### 2.2 Software
The firmware is written in C/C++ with the Arduino framework in PlatformIO using `painlessMesh`, `Blynk`, `OneWire`, `DallasTemperature`, and `LiquidCrystal_I2C`.

- **Sensor Nodes (`node1_main.cpp`, `node2_main.cpp`, `mesh_config.h`):**
  Use a non-blocking `loop()` calling `mesh.update()` continuously. Every `2 s`, the node requests a DS18B20 conversion (`setWaitForConversion(false)`), reads the result after `800 ms`, and broadcasts `"NODE_ID;temperature;door"` (e.g., `"1;5.20;0"`, or `-127.00` if the probe is not detected). Door state changes trigger an immediate broadcast.
- **Gateway (`gateway_main.cpp`):**
  Acts as the `painlessMesh` root (`mesh.setRoot(true)`) and joins 2.4 GHz WiFi (`MESH_CHANNEL = 11`). Incoming packets are queued into `rxQ` and processed across five FreeRTOS tasks (`rxTask`, `statusTask`, `alarmTask`, `displayTask` on Core 1; `blynkTask` on Core 0).

#### Gateway Status Rules
| Status | Condition | LED | Buzzer |
| :--- | :--- | :--- | :--- |
| **SAFE** | All temperatures in safe range, no door open for long, and all nodes sending data | Green | Off |
| **WARNING** | Door open for `10 s`, or temperature out of safe range (or `-127` fault), or node sends no data for `20 s` | Yellow | Short beep every `2 s` |
| **DANGER** | Door open for `20 s`, or temperature out of safe range for `20 s` | Red | Fast beeping |

#### Blynk Datastreams & Events
| Pin | Name | Type | Description |
| :---: | :--- | :--- | :--- |
| `V0` | Fridge Temp | Double | Temperature of the fridge (°C) |
| `V1` | Fridge Door | Integer | Door of the fridge (`1` = open, `0` = closed) |
| `V2` | Freezer Temp | Double | Temperature of the freezer or cooler box (°C) |
| `V3` | Freezer Door | Integer | Door of the freezer (`1` = open, `0` = closed) |
| `V4` | Status | String | `SAFE`, `WARNING`, or `DANGER` |
| `V5` | Silence Alarm | Integer (0–1) | Button to silence the alarm |

### 2.4 Build and Upload Order
1. Enter local WiFi and Blynk credentials in `secrets.h` (do not commit real values).
2. Ensure `MESH_CHANNEL` (`11` in `mesh_config.h`) matches your 2.4 GHz WiFi network channel across all three boards.
3. Flash in order: **Gateway** → **Sensor Node 1** → **Sensor Node 2**.
4. Verify `RX node 1: ...` and `RX node 2: ...` on the Gateway Serial Monitor (`115200` baud).


## 3. Testing and Evaluation

### 3.1 Testing
The system was tested step by step with 2 sensor nodes and 1 gateway. The full table of 13 tests is in [docs/test-results.md](docs/test-results.md).

### 3.2 Result
The sensor nodes send their data through the mesh and the gateway receives it. The gateway shows the temperatures and the status on the LCD, the LEDs, and in the Blynk app. When both temperatures were out of the safe range (about 30 C), the status was DANGER with the red LED on.

![Blynk web dashboard](docs/screenshots/blynk-web-dashboard.png)
![Blynk mobile app](docs/screenshots/blynk-mobile-app.png)
![Gateway LCD and LEDs](docs/photos/full-system-danger-status.jpg)

### 3.3 Evaluation
The main data path works. Sensor Node 1 sometimes sends -127.00, so its probe connection must be checked again. Tests 7, 8, 10, 11, and 12 are still to be tested.


## 4. Conclusion
The Cold-Chain & Door Monitor demonstrates a practical, affordable IoT solution for preventing spoilage of food, medicine, and other things in fridges, freezers, and cooler boxes. The system provides dependable local alerts alongside mobile monitoring and remote alarm silencing. Future enhancements could include battery power with ESP32 deep sleep for portable cooler boxes, SD-card/cloud historical logging for compliance audits, and PCB enclosure packaging for commercial market deployment.

## References
1. Espressif Systems, "ESP32 Series Datasheet." [Online]. Available: https://www.espressif.com/sites/default/files/documentation/esp32_datasheet_en.pdf. Accessed: Dec. 13, 2026.
2. Analog Devices, "DS18B20 Programmable Resolution 1-Wire Digital Thermometer Datasheet." [Online]. Available: https://www.analog.com/media/en/technical-documentation/data-sheets/DS18B20.pdf. Accessed: Dec. 13, 2026.
3. painlessMesh Contributors, "painlessMesh library," GitLab. [Online]. Available: https://gitlab.com/painlessMesh/painlessMesh. Accessed: Dec. 13, 2026.
4. Blynk, "Blynk IoT Documentation." [Online]. Available: https://docs.blynk.io. Accessed: Dec. 13, 2026.
5. Real Time Engineers Ltd., "The FreeRTOS Reference Manual," V10.0.0, 2018. [Online]. Available: https://www.freertos.org/media/2018/FreeRTOS_Reference_Manual_V10.0.0.pdf. Accessed: Dec. 13, 2026.
6. M. Burton, "Arduino-Temperature-Control-Library (DallasTemperature)," GitHub. [Online]. Available: https://github.com/milesburton/Arduino-Temperature-Control-Library. Accessed: Dec. 13, 2026.
7. P. Stoffregen, "OneWire library," GitHub. [Online]. Available: https://github.com/PaulStoffregen/OneWire. Accessed: Dec. 13, 2026.
8. M. Schwartz, "LiquidCrystal_I2C library," GitHub. [Online]. Available: https://github.com/marcoschwartz/LiquidCrystal_I2C. Accessed: Dec. 13, 2026.
9. PlatformIO, "PlatformIO Documentation." [Online]. Available: https://docs.platformio.org. Accessed: Dec. 13, 2026.
 
