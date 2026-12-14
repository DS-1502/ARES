#include <SPI.h>
#include <MFRC522.h>
#include <LiquidCrystal.h>

// LCD: RS, E, D4, D5, D6, D7
LiquidCrystal lcd(A0, A1, A2, A3, A4, A5);

// RC522
#define SS_PIN 10
#define RST_PIN 6
MFRC522 rfid(SS_PIN, RST_PIN);

// Actual LED wiring
#define GREEN_LED 8
#define RED_LED 4

// HC-SR04
#define TRIG_PIN 9
#define ECHO_PIN 7

// Authorised card UID: 61:12:DA:17
const byte authorizedUID[] = {0x61, 0x12, 0xDA, 0x17};
const byte UID_LENGTH = sizeof(authorizedUID);

const float DETECTION_LIMIT_CM = 30.0;
const unsigned long ACCESS_DISPLAY_MS = 3000;
const unsigned long DISTANCE_INTERVAL_MS = 300;

float distanceCm = -1.0;
bool accessGranted = false;
bool accessDenied = false;
unsigned long accessTime = 0;
unsigned long lastDistanceUpdate = 0;

void setIdleLEDs() {
  digitalWrite(GREEN_LED, LOW);
  digitalWrite(RED_LED, HIGH);
}

void setApprovedLEDs() {
  digitalWrite(GREEN_LED, HIGH);
  digitalWrite(RED_LED, LOW);
}

void setDeniedLEDs() {
  digitalWrite(GREEN_LED, LOW);
  digitalWrite(RED_LED, HIGH);
}

float readDistanceCm() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  unsigned long duration = pulseIn(ECHO_PIN, HIGH, 25000UL);
  if (duration == 0) return -1.0;
  return (duration * 0.0343) / 2.0;
}

bool isAuthorisedCard() {
  if (rfid.uid.size != UID_LENGTH) return false;
  for (byte i = 0; i < UID_LENGTH; i++) {
    if (rfid.uid.uidByte[i] != authorizedUID[i]) return false;
  }
  return true;
}

void updateLCD() {
  lcd.setCursor(0, 0);
  if (accessGranted) {
    lcd.print("ACCESS APPROVED ");
  } else if (accessDenied) {
    lcd.print("ACCESS DENIED   ");
  } else {
    lcd.print("RFID: NOT SCANNED");
  }

  lcd.setCursor(0, 1);
  if (distanceCm < 0) {
    lcd.print("DIST: NO ECHO    ");
  } else if (distanceCm <= DETECTION_LIMIT_CM) {
    lcd.print("OBJECT DETECTED  ");
  } else {
    lcd.print("DIST:");
    lcd.print(distanceCm, 1);
    lcd.print(" cm       ");
  }
}

void setup() {
  pinMode(GREEN_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  digitalWrite(GREEN_LED, LOW);
  digitalWrite(RED_LED, LOW);
  delay(50);
  setIdleLEDs();

  Serial.begin(9600);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  digitalWrite(TRIG_PIN, LOW);

  lcd.begin(16, 2);
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("ARES SECURITY");
  lcd.setCursor(0, 1);
  lcd.print("INITIALIZING...");

  SPI.begin();
  rfid.PCD_Init();

  delay(800);
  lcd.clear();
  updateLCD();

  Serial.println(F("ARES system ready."));
  Serial.println(F("Scan an RFID card."));
}

void loop() {
  if (millis() - lastDistanceUpdate >= DISTANCE_INTERVAL_MS) {
    lastDistanceUpdate = millis();
    distanceCm = readDistanceCm();
    updateLCD();

    Serial.print(F("Distance: "));
    if (distanceCm < 0) {
      Serial.println(F("No echo"));
    } else {
      Serial.print(distanceCm, 1);
      Serial.println(F(" cm"));
    }
  }

  if ((accessGranted || accessDenied) &&
      millis() - accessTime >= ACCESS_DISPLAY_MS) {
    accessGranted = false;
    accessDenied = false;
    setIdleLEDs();
    updateLCD();
  }

  if (!rfid.PICC_IsNewCardPresent()) return;
  if (!rfid.PICC_ReadCardSerial()) return;

  Serial.print(F("Card UID: "));
  for (byte i = 0; i < rfid.uid.size; i++) {
    if (rfid.uid.uidByte[i] < 0x10) Serial.print('0');
    Serial.print(rfid.uid.uidByte[i], HEX);
    if (i + 1 < rfid.uid.size) Serial.print(':');
  }
  Serial.println();

  if (isAuthorisedCard()) {
    accessGranted = true;
    accessDenied = false;
    setApprovedLEDs();
    Serial.println(F("ACCESS APPROVED"));
  } else {
    accessGranted = false;
    accessDenied = true;
    setDeniedLEDs();
    Serial.println(F("ACCESS DENIED"));
  }

  accessTime = millis();
  updateLCD();

  rfid.PICC_HaltA();
  rfid.PCD_StopCrypto1();
  delay(300);
}
