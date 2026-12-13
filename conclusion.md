# Conclusion

The Cold-Chain Temperature and Door Monitor implements a low-cost architecture using three ESP32 boards, two DS18B20 temperature probes, reed switches, painlessMesh and Blynk. The gateway combines local LCD, LED and buzzer outputs with remote monitoring. Its FreeRTOS design uses dual-core task execution, queues, mutexes and software timers, integrating eight laboratory modules (1–5, 7, 9 and 10).

The reported tests demonstrate mesh reception from both sensor nodes, basic gateway peripheral operation, door-state transmission, a plausible Node 2 temperature and Blynk connectivity. However, Node 1 returned -127 °C and the remaining alarm, timing, offline detection, silence and notification tests have not been completed. Thus the prototype demonstrates partial integration rather than complete acceptance. Repairing the sensor circuit and completing the verification matrix are required before claiming full functionality.

Future improvements include battery-powered sensor nodes, power-saving operation, additional sensor nodes and persistent temperature logging.

Source: project report, Sections 3.2–3.3 and Chapter 4.
