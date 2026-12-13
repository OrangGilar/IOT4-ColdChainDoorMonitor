# Gateway Breadboard

The gateway is an ESP32 that acts as the mesh root, shows the status locally and forwards the data to Blynk.

| Component | ESP32 pin | Notes |
|---|---|---|
| I2C LCD 16x2 (SDA) | GPIO 21 | I2C address 0x27 (0x3F on some modules) |
| I2C LCD 16x2 (SCL) | GPIO 22 | |
| I2C LCD 16x2 (VCC / GND) | 5V (VIN) / GND | |
| Green LED (SAFE) | GPIO 26 | Through a resistor |
| Yellow LED (WARNING) | GPIO 33 | Through a resistor |
| Red LED (DANGER) | GPIO 32 | Through a resistor |
| Buzzer | GPIO 25 | |
| Silence button | GPIO 14 | Other leg to GND, internal pull-up enabled |

Photo of the real circuit: `docs/photos/gateway-breadboard.jpg`
