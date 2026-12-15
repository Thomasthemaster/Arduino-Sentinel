/*
Made by Thomas Hung
11/09/2026
Edited 12/14/2026

**FOR WOKWI SIMULATION ONLY: BLUE CARD IS THE AUTHORIZED UID.**
*/

#include <Keypad.h>
#include <LiquidCrystal_I2C.h>
#include <Servo.h>
#include <SPI.h>
#include <MFRC522.h>
#include <string.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

const int buzzPin = A3;
const int redLED = 0;
const int greenLED = 1;
const int servoPin = 10;
const int sdaPin = A2;
const int rstPin = A1;

Servo lock;
MFRC522 rfid(sdaPin, rstPin);

const int maxTries = 4;
int tries = 0;
const int lockoutTime = 15;
int countdown;
int breaches = 0;

const int lockedPos = 0;
const int unlockedPos = 90;
int delayTime = 3500;
int littleDelay = 25;

byte position = 0;
char enteredPIN[5];
char correctPIN[5] = "0000";

byte correctCard[] = {0xF1, 0x3F, 0x50, 0x01};

// Number of rows and columns
const byte ROWS = 4;
const byte COLS = 4;

// Keypad layout
char keys[ROWS][COLS] = {
  { '1', '2', '3', 'A' },
  { '4', '5', '6', 'B' },
  { '7', '8', '9', 'C' },
  { '*', '0', '#', 'D' }
};

// Arduino pin connections
byte rowPins[ROWS] = { 9, 8, 7, 6 };
byte colPins[COLS] = { 5, 4, 3, 2 };

// Create keypad object
Keypad myKeypad = Keypad(
  makeKeymap(keys),
  rowPins,
  colPins,
  ROWS,
  COLS);

void playCorrectSound() {
  tone(buzzPin, 1319); 
  delay(130);
  tone(buzzPin, 1760); 
  delay(250);
  noTone(buzzPin);    
}

void playIncorrectSound() {
  tone(buzzPin, 147); 
  delay(180);
  noTone(buzzPin);    
  delay(80);
  
  tone(buzzPin, 147); 
  delay(300);
  noTone(buzzPin);
}

void lockout() {
  countdown = lockoutTime + (lockoutTime * breaches);
  digitalWrite(redLED, HIGH);
  for (countdown; countdown > 0; countdown--) {
    for (int freq = 500; freq <= 1500; freq += 10) {
    tone(buzzPin, freq);
    delay(5);
  }
    lcd.clear();
    lcd.home();
    lcd.print("SECURITY BREACH");
    lcd.setCursor(0, 1);
    lcd.print("RETURNS IN...");
    lcd.print(countdown);
    for (int freq = 1500; freq >= 500; freq -= 10) {
    tone(buzzPin, freq);
    delay(5);
  }
  }
  digitalWrite(redLED, 0);
  noTone(buzzPin);
  tries = 0;
  breaches++;
}

void initialize() {
  position = 0;
  enteredPIN[0] = '\0';
  lcd.clear();
  lcd.home();
  lcd.print("Enter PIN or");
  lcd.setCursor(0, 1);
  lcd.print("Scan Keycard");
  lock.write(lockedPos);
}

void checkCard() {
  bool cardCorrect = true;
  if (rfid.PICC_IsNewCardPresent()){
    if (rfid.PICC_ReadCardSerial()) {
      if (rfid.uid.size == sizeof(correctCard)) {
        for (byte j = 0; j < sizeof(correctCard); j++) {
          if (rfid.uid.uidByte[j] != correctCard[j]) {
            cardCorrect = false;
          }
        }
        if (cardCorrect) {
          unlock();
        }
        else {
          lockUp();
        }
      }
      else {
        lockUp();
      }
      rfid.PICC_HaltA();
      rfid.PCD_StopCrypto1();
      delay(delayTime);
      digitalWrite(redLED, 0);
      digitalWrite(greenLED, 0);
      initialize();
    }
  }
}

void unlock() {
  lcd.clear();
  lcd.setCursor(0, 0);        
  lcd.print("Access Granted!");
  digitalWrite(greenLED, HIGH);
  lock.write(unlockedPos);
  playCorrectSound();
  tries = 0;
  breaches = 0;
}

void lockUp() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Access Denied!");
  digitalWrite(redLED, HIGH);
  playIncorrectSound();
  tries++;
  if (tries >= maxTries) {
  lockout();
  }
}

void setup() {
  SPI.begin();
  rfid.PCD_Init();

  pinMode(buzzPin, OUTPUT);
  pinMode(redLED, OUTPUT);
  pinMode(greenLED, OUTPUT);
  
  lock.attach(servoPin);

  digitalWrite(redLED, 0);
  digitalWrite(greenLED, 0);

  lcd.init();
  lcd.backlight();

  initialize();
}

void loop() {
  char key = myKeypad.getKey();

  if (position == 4) {
    if (strcmp(enteredPIN, correctPIN) == 0) {
      unlock();
    }
    else {
      lockUp();
    }
    delay(delayTime);
    digitalWrite(redLED, 0);
    digitalWrite(greenLED, 0);
    initialize();
  }

  if (key) {
    if (key == '*') {
      initialize();
    }
    if (key >= '0' && key <= '9' && position < 4) {
    enteredPIN[position] = key;
    position++;
    enteredPIN[position] = '\0';
    lcd.print("*");
    }
  }
  checkCard();
  delay(littleDelay);
}
