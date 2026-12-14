# ARES — RFID Access Control & Proximity Monitoring

ARES is an Arduino Uno R3 prototype combining RFID card verification with ultrasonic proximity measurement. Access status is indicated by red/green LEDs, while a 16×2 parallel LCD displays the system state and distance.

## Hardware demonstration

| Standby — awaiting RFID scan | Authorised RFID scan |
|---|---|
| ![Red LED standby](images/idle-red.jpg) | ![Green LED authorised](images/access-approved-green.jpg) |
| Red ON · Green OFF | Green ON · Red OFF |

## Features

- MFRC522 RFID UID verification.
- HC-SR04 distance measurement.
- Red/green access-status indication.
- 16×2 LCD status and distance display.
- `OBJECT DETECTED` indication at or below 30 cm.

## Hardware

Arduino Uno R3, JHD162A 16×2 parallel LCD, MFRC522, HC-SR04, two LEDs, two 220 Ω resistors, breadboard and jumper wires.

See **[HARDWARE_AND_PIN_MAPPING.md](HARDWARE_AND_PIN_MAPPING.md)** for component connections, pin mapping and power requirements.

## Upload

1. Install **MFRC522 by GithubCommunity** through Arduino IDE Library Manager.
2. Open `ARES.ino`.
3. Select Arduino Uno and the correct serial port.
4. Confirm the authorised card UID (`61:12:DA:17`) matches your card.
5. Upload the sketch.

`SPI` and `LiquidCrystal` are included with the Arduino IDE.

## Team

**Dhvan Shah**

*Academic prototype. UID-based card checking is a basic demonstration mechanism, not a high-security authentication system.*
