# Hardware and circuit documentation

Cold-Chain Temperature and Door Monitor | Group IP-4 | Role 5

## System configuration

Three USB-powered ESP32 DevKit boards on separate breadboards: Node 1 monitors a fridge (2–8 °C), Node 2 monitors a freezer/cooler box (-25 to -10 °C), and the gateway receives measurements over painlessMesh and drives local outputs and Blynk.

## Sensor nodes (breadboards 1 and 2)

![Sensor node wiring](schematics/sensor-node.png)

| Component terminal | Connection |
|---|---|
| DS18B20 VDD | 3.3 V |
| DS18B20 GND | GND |
| DS18B20 DQ | GPIO4 |
| 4.7 kΩ pull-up | Between GPIO4 and 3.3 V |
| Reed switch terminal 1 | GPIO27 (INPUT_PULLUP) |
| Reed switch terminal 2 | GND |

Door closed = LOW (0); door open = HIGH (1). Both nodes use identical wiring, but different node IDs. A reading of -127 °C indicates sensor detection failure.

## Gateway (breadboard 3)

![Gateway wiring](schematics/gateway.png)

| Component | ESP32 connection |
|---|---|
| LCD SDA | GPIO21 |
| LCD SCL | GPIO22 |
| LCD VCC / GND | VIN (5 V) / GND |
| Green LED | GPIO26 via 220 Ω series resistor to LED anode; cathode to GND |
| Yellow LED | GPIO33 via 220 Ω series resistor to LED anode; cathode to GND |
| Red LED | GPIO32 via 220 Ω series resistor to LED anode; cathode to GND |
| Active buzzer | GPIO25 control; ground common |
| Silence push button | GPIO14 to GND |

LCD I2C address: `0x27`. Check the LCD backpack's I2C pull-up voltage; if it pulls up to 5 V, use a bidirectional I2C level shifter to protect ESP32 GPIOs. Check buzzer current and use a suitable driver if necessary. These are recommended hardware checks, not confirmed additions to the prototype. Verify probe wire colors against the actual part documentation. Diagrams are reconstructed from report Section 2.1 and are not photographs or verified as-built schematics.

## Components

| Component | Quantity |
|---|---:|
| ESP32 DevKit | 3 |
| DS18B20 waterproof probe | 2 |
| 4.7 kΩ resistor | 2 |
| Reed switch and magnet | 2 |
| 16x2 I2C LCD | 1 |
| Active buzzer | 1 |
| Green/yellow/red LEDs | 3 total |
| 220 Ω resistor | 3 |
| Push button | 1 |
| Breadboard | 3 |

Source: IOT_FinalProject(2).pdf, Section 2.1, Table 2 and Appendix A.
