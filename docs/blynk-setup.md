# Blynk Setup

Template: **Cold Chain Monitor** (ESP32, WiFi). The gateway sends the data every 2 seconds.

## Datastreams

| Pin | Name | Type | Direction | Meaning |
|---|---|---|---|---|
| V0 | Fridge Temp | Double (°C) | Gateway to Blynk | Node 1 temperature |
| V1 | Fridge Door | Integer 0/1 | Gateway to Blynk | 1 = door open |
| V2 | Freezer Temp | Double (°C) | Gateway to Blynk | Node 2 temperature |
| V3 | Freezer Door | Integer 0/1 | Gateway to Blynk | 1 = door open |
| V4 | Status | String | Gateway to Blynk | SAFE, WARNING or DANGER |
| V5 | Silence | Integer 0/1 | Blynk to gateway | Push button that silences the buzzer |

## Events (push alerts)

| Event code | Sent when | Message |
|---|---|---|
| `warning` | The overall status rises to WARNING | Warning: please check the fridge/freezer |
| `danger` | The overall status rises to DANGER | DANGER: check the fridge/freezer now! |

An event is sent only when the status gets worse, so the phone is not spammed while the status stays the same.

## Dashboard

Gauges for V0 and V2, labels for V1, V3 and V4, a time-series chart for V0 and V2, and a push button on V5.

Screenshots: `docs/blynk/` (dashboard, events and the push notification on the phone).
