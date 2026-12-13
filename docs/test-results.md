# Test Results

Tested on 13 December 2026 with 2 sensor nodes and 1 gateway (all powered by USB).

| No | Test | Expected result | Result |
|---|---|---|---|
| 1 | Gateway output (LCD, 3 LEDs, buzzer, button) with a test program | LCD shows text, LEDs light one by one, buzzer sounds, button is read | Passed |
| 2 | Mesh link from both sensor nodes to the gateway | Serial Monitor shows "RX node 1" and "RX node 2" | Passed |
| 3 | Temperature of Sensor Node 2 | A temperature value near the room temperature is shown | Passed |
| 4 | Temperature of Sensor Node 1 | A temperature value near the room temperature is shown | Passed (30.31 C shown), but -127.00 appears sometimes |
| 5 | Door state sent to the gateway | Gateway shows the door state of each node | Passed (door OPEN was shown) |
| 6 | Blynk dashboard connection | Device is shown as online | Passed |
| 7 | Door open for 10 s | Status WARNING, yellow LED, short beep | To be tested |
| 8 | Door open for 20 s | Status DANGER, red LED, fast beeping | To be tested |
| 9 | Temperature out of the safe range (about 30 C) | Status DANGER, red LED | Passed (DANGER shown on LCD, LED, and Blynk) |
| 10 | Sensor node is turned off for 20 s | Status WARNING | To be tested |
| 11 | Silence with the push button | Buzzer stops, LCD shows M | To be tested |
| 12 | Silence with the Blynk button | Buzzer stops, LCD shows M | To be tested |
| 13 | Readings and status in the Blynk app | App shows the two temperatures and the status | Passed |

## Evidence
- Blynk web dashboard: `screenshots/blynk-web-dashboard.png`
- Blynk mobile app: `screenshots/blynk-mobile-app.png`
- Gateway LCD and red LED showing DANGER: `photos/full-system-danger-status.jpg`

## Known issue
Sensor Node 1 sometimes sends -127.00 (the DS18B20 probe is not detected for that reading). The probe connection and the pull-up resistor must be checked again.
