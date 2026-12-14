# Hardware & Pin Mapping

ARES is built around an Arduino Uno R3 with a JHD162A 16×2 parallel LCD, MFRC522 RFID reader, HC-SR04 ultrasonic sensor and two status LEDs.

## Components

| Component | Function |
|---|---|
| Arduino Uno R3 | Main controller |
| JHD162A 16×2 LCD | RFID status and distance display |
| MFRC522 / RC522 | Reads compatible 13.56 MHz RFID cards/tags |
| HC-SR04 | Measures distance to nearby objects |
| Green LED + 220 Ω resistor | Authorised access |
| Red LED + 220 Ω resistor | Standby / denied access |
| Breadboard and jumper wires | Circuit connections |

## Arduino pin mapping

| Arduino pin | Connection |
|---|---|
| A0 | LCD RS |
| A1 | LCD Enable (E) |
| A2 | LCD D4 |
| A3 | LCD D5 |
| A4 | LCD D6 |
| A5 | LCD D7 |
| D4 | Red LED through its own 220 Ω resistor |
| D6 | RC522 RST |
| D7 | HC-SR04 ECHO |
| D8 | Green LED through its own 220 Ω resistor |
| D9 | HC-SR04 TRIG |
| D10 | RC522 SDA / SS |
| D11 | RC522 MOSI |
| D12 | RC522 MISO |
| D13 | RC522 SCK |

## JHD162A LCD connections

| LCD pin | Connection |
|---|---|
| 1 VSS | GND |
| 2 VDD | 5V |
| 3 VO | Contrast input; potentiometer wiper if fitted |
| 4 RS | A0 |
| 5 RW | GND |
| 6 E | A1 |
| 7–10 D0–D3 | Not connected (4-bit mode) |
| 11 D4 | A2 |
| 12 D5 | A3 |
| 13 D6 | A4 |
| 14 D7 | A5 |
| 15 LED+ | 5V through suitable current-limiting resistor, if required by the module |
| 16 LED− | GND |

For contrast adjustment, use a 10 kΩ potentiometer: outer terminals to 5V and GND; middle terminal (wiper) to LCD pin 3 (VO).

## MFRC522 RFID connections

| RC522 pin | Connection |
|---|---|
| 3.3V | 3.3V supply |
| GND | Common GND |
| RST | D6 |
| SDA / SS | D10 |
| MOSI | D11 |
| MISO | D12 |
| SCK | D13 |
| IRQ | Not connected |

**Voltage caution:** RC522 is a 3.3 V device. Never power it from 5V. Use suitable 3.3 V logic-level shifting on Uno-to-RC522 signals SDA/SS, SCK, MOSI and RST. RC522 MISO can connect directly to the Uno input.

## HC-SR04 and LEDs

**HC-SR04:** VCC → 5V; GND → common GND; TRIG → D9; ECHO → D7.

**LEDs:** Red LED anode (long leg) connects to D4 through its own 220 Ω resistor; green LED anode connects to D8 through its own 220 Ω resistor. Both cathodes (short legs) connect to common GND.

## Power and operation

- LCD and HC-SR04 use 5V.
- RC522 uses 3.3V only.
- All components share Arduino GND. A breadboard ground rail can be used as the common point.
- Check for split breadboard rails and bridge the halves where needed.
- Standby: red ON, green OFF.
- Authorised UID: green ON, red OFF.
- Unauthorised UID: red ON, green OFF.
- Ultrasonic readings refresh independently. At 30 cm or less, the LCD displays `OBJECT DETECTED`.

Proximity measurement is independent of RFID access verification.
