HARMFUL GAS LEAKAGE DETECTION SYSTEM - WOKWI

Files:
- sketch.ino: ESP32 code
- diagram.json: circuit layout
- libraries.txt: required Arduino libraries
- chips/mq135 and chips/mq6: custom gas-sensor simulation chips

Simulation:
1. Create/open a Wokwi ESP32 project.
2. Add/import sketch.ino and diagram.json.
3. Add the custom chip folders as Wokwi custom chips if your Wokwi editor supports project custom chips; otherwise replace each custom chip with a potentiometer and connect its SIG pin to GPIO34 / GPIO35.
4. Install DHT sensor library and Adafruit Unified Sensor if prompted.
5. Start simulation and open Serial Monitor at 115200 baud.
6. Adjust the MQ135 and MQ6 gas-level sliders. Safe < 350, Warning 350-649, Danger >= 650.

For potentiometer fallback: use two 10k potentiometers; connect VCC to 3V3, GND to GND, and SIG to GPIO34 / GPIO35. In diagram.json replace the custom sensor parts and their VCC/GND/output connections with wokwi-potentiometer parts.

IMPORTANT: These thresholds are demonstration values only. Wokwi simulation is not a safety test. Real MQ sensors need warm-up, calibration, voltage conditioning, and certified gas detectors for industrial use. This starter simulation provides local LED/buzzer alerts and Serial Monitor output; Blynk/mobile notifications are not configured in this version.
