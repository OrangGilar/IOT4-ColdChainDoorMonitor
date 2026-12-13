# IOT4-ColdChainDoorMonitor

Group 4 members:
- Yohana Indah Nathania Br Sitohang (2406368946)
- Nayla Pramesti Adhina (2406368901)
- Rafael Raditya Setyono (2406369040)
- Muhammad Naufal Gilardino (2406450434)
- Raul Fadila Bagus Sumaryada (2406450466)


## 1. Introduction

### 1.1 Background
Short-lived goods, including fresh food ingredients, vaccines, medicines, and others, require strict temperature control inside refrigerators, freezers, or portable cooler boxes. In everyday life, homemakers, people who cook regularly and store cooking stock, and market traders who rely on cooler boxes often have no way of knowing whether their storage temperature is still safe. Market traders frequently discover spoiled or foul-smelling goods only after the damage has already occurred, resulting in direct financial loss. Doors accidentally left slightly open or failing cooling units can raise internal temperatures before anyone notices. Manual checking is inconsistent and easy to forget, while commercial cold-chain monitors are typically expensive and overly complicated for everyday users.

### 1.1 Proposed Solution
The Cold-Chain & Door Monitor watches each storage unit all the time and tells the user as soon as something looks wrong. Each unit gets a sensor node with a DS18B20 temperature probe and a reed switch on the door. The nodes broadcast one short text message every two seconds, and immediately when the door changes, to a gateway over a painlessMesh network. The gateway keeps the state of both units, works out an overall status, and reports it in three ways at once: a 16x2 LCD, a green, yellow and red LED set with a buzzer, and the Blynk app on the user's phone. The alarm can be silenced with a physical button on the gateway or with a button in the app.

| Status | When it applies | Output |
|---|---|---|
| SAFE | Every node reports in range, door closed, node online | Green LED |
| WARNING | Door open more than 10 s, temperature out of range, sensor fault, or a node silent for 20 s | Yellow LED, short beep every 2 s, Blynk "warning" event |
| DANGER | Door open more than 20 s, or temperature out of range for more than 20 s | Red LED, fast beeping, Blynk "danger" event |


## 2. Implementation

### 2.1 Hardware
| Part | Qty | Used on |
|---|---|---|
| ESP32 DevKit | 3 | All boards |
| DS18B20 waterproof probe | 2 | Sensor nodes |
| 4.7 kΩ resistor | 2 | Pull-up for each probe |
| Reed switch with magnet | 2 | Sensor nodes (a normal switch works for demos) |
| 16x2 LCD with I2C backpack | 1 | Gateway |
| Active buzzer | 1 | Gateway |
| LEDs (green, yellow, red) and 220 Ω resistors | 3 + 3 | Gateway |
| Push button | 1 | Gateway |
| Breadboards, jumper wires, USB cables | | All |

### 2.2 Software
```
IOT4-ColdChainDoorMonitor/
  platformio.ini
  README.md
  src/gateway.cpp
  src/sensor_node.cpp
  docs/report.pdf
  docs/photos/
  docs/diagrams/
```

To be continued

### 2.3 Blynk setup
| Pin | Name | Type |
|---|---|---|
| V0 | Fridge Temp | Double |
| V1 | Fridge Door | Integer |
| V2 | Freezer Temp | Double |
| V3 | Freezer Door | Integer |
| V4 | Status | String |
| V5 | Silence Alarm | Integer 0 to 1, button |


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
1. Espressif Systems, "ESP32 Series Datasheet," Version 4.5, 2024. [Online]. Available: https://www.espressif.com/sites/default/files/documentation/esp32_datasheet_en.pdf
2. Analog Devices (Maxim Integrated), "DS18B20 Programmable Resolution 1-Wire Digital Thermometer Datasheet," Rev. 6, 2019. [Online]. Available: https://www.analog.com/media/en/technical-documentation/data-sheets/DS18B20.pdf
3. painlessMesh Contributors, "painlessMesh Library Documentation for ESP32 and ESP8266," GitLab, 2024. [Online]. Available: https://gitlab.com/painlessMesh/painlessMesh
4. Blynk Inc., "Blynk IoT Platform Documentation: Datastreams, Events, and ESP32 Library," 2024. [Online]. Available: https://docs.blynk.io/
5. M. Burton, "Arduino-Temperature-Control-Library (DallasTemperature)," GitHub Repository, 2024. [Online]. Available: https://github.com/milesburton/Arduino-Temperature-Control-Library 
