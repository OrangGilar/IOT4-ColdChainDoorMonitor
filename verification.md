# End-to-end verification log

**Role 5:** Raul Fadila Bagus Sumaryada — Group IP-4  
**Reported integration date:** 12 December 2026  
**Source:** IOT_FinalProject(2).pdf, Sections 2.3 and 3.1–3.3.

Results below are transcribed from the project report, not newly executed tests. No raw serial capture or photos were supplied.

## Setup

1. Upload the gateway firmware, then Sensor Node 1 and Sensor Node 2.
2. Ensure all mesh prefixes, ports and channels agree. The report uses channel 11; the gateway's 2.4 GHz Wi-Fi must match.
3. Open gateway Serial Monitor and Blynk dashboard. Verify local LCD, LEDs and buzzer.
4. Establish a safe baseline (both probes valid, temperatures within respective ranges, doors closed) before isolated alarm tests. Fix Node 1 first if necessary.

## Test log

| ID | Procedure | Expected | Reported actual / status |
|---|---|---|---|
| T01 | Run gateway output test program | LCD text, LEDs, buzzer and button work | PASS |
| T02 | Power both sensor nodes; observe gateway serial | RX node 1 and RX node 2 | PASS |
| T03 | Read Node 2 at room temperature | Plausible room temperature | PASS; example 24.12 °C |
| T04 | Read Node 1 at room temperature | Plausible room temperature | FAIL; -127.00 °C |
| T05 | Move reed switch magnet | Door state received | PASS; OPEN shown |
| T06 | Connect gateway to Blynk | Device online | PASS |
| T07 | Open door for 10 s | WARNING, yellow LED, short beep | PENDING |
| T08 | Keep door open for 20 s | DANGER, red LED, fast beep | PENDING |
| T09 | With doors closed, keep a valid temperature outside safe range for 20 s | WARNING then DANGER | PENDING |
| T10 | Disconnect a previously reporting node for 20 s, with other conditions safe | WARNING | PENDING |
| T11 | During an active alarm, press physical silence button | Buzzer stops; LCD shows M; LED remains active | PENDING |
| T12 | During an active alarm, press Blynk V5 silence button | Buzzer stops; LCD shows M | PENDING |
| T13 | Trigger warning/danger with Blynk online | Readings/status update and notification arrives | PENDING |

**Summary:** 5 passed, 1 failed, 7 pending (13 total). Full end-to-end acceptance is not yet established.

## Reported serial example

```text
RX node 2: 24.12 C, door OPEN
```

The report also records Node 1 at -127.00 °C and Blynk online. These are report excerpts, not a complete timestamped raw log.

## Follow-up verification

- Inspect Node 1 power, ground, GPIO4, pull-up resistor and probe continuity; rerun T04.
- Measure the 2-second reporting interval and immediate door-change transmission.
- Verify SAFE baseline, LCD readings of both nodes, alarm recovery and silence reset upon worsening or return to SAFE.
- Disconnect internet while retaining local mesh connectivity and verify local alarms still operate.
- Record timestamps, firmware commit, expected/actual outputs and evidence for each rerun.

## Evidence to collect

Add actual gateway serial capture, Blynk screenshots and LCD/LED photographs under `docs/evidence/` when available. Do not include Wi-Fi credentials or Blynk tokens.

| Date/time | Firmware commit | Test ID | Actual result | Status | Evidence |
|---|---|---|---|---|---|
| TBD | TBD | T04 / T07–T13 | Awaiting rerun | Pending | TBD |
