# Arduino Sentinel
A lock system that can be used on doors, gates, etc. with dual verification methods: PIN (keypad) & RFID (keycard) with an I2C LCD to display information along with LEDs and a Passive Buzzer for effects.

---

## 🚀 How It Works

The I2C LCD prompts for a PIN/keycard scan, in which the user can type in a 4-digit PIN in the keypad or scan their keycard. If the user types in a 4-digit PIN, the Arduino then checks it against the verified pin. If the user scans their keycard, the RFID Reader checks it against the authorized UID (Unique ID). If the pin entered is correct or keycard is authorized, the Servo will turn to the unlocked position for a short period of time. If the pin entered is incorrect or keycard is unauthorized, the Servo will stay in the locked position, and that incorrect try will be logged. If a user reaches or exceeds the maximum number of tries available, the system will undergo a lockdown. The user must wait until the lockdown finishes. The length of the lockdown entirely depends on the amount of lockdowns in the past. 

### Hardware
- **Development Board:** Arduino Nano
- **Main Component(s):** 4x4 Membrane Switch (Keypad) + RFID-RC522 {MFRC522 Chip} + I2C LCD
- **Software:** Arduino IDE

### Cool Features
- Lockdown/anti-breach system
- Ability to clear using "*" on the keypad
- Lockdown time escalation
- Dual Verification Methods: PIN + Keycard

---

## ⚙️ Setup Instructions

1. Install the Arduino IDE.
2. Install the **Servo** library (version 1.3.0 used).
3. Install the **LiquidCrystal_I2C** library (version 2.0.0 used).
4. Install the **Keypad** library (version 3.1.1 used).
5. Install the **MFRC522** library (version 1.4.12 used).
6. Connect the components according to the wiring diagram (or the simulation) and pinout table.
7. Open `Arduino_Sentinel.ino`.
8. Select Arduino Nano (or other, but you'd have to change the wiring for the pins as SPI pins vary across microcontrollers) as the board and upload the sketch.

Make sure the required libraries are installed before compiling.

---

## 📊 Circuit Layouts

### Wiring Diagram

Below is the wiring diagram for the project:

![Wiring Diagram](Arduino_Sentinel.png)

A Wire Pinout Table has been also been made for ease of creating this project yourself:
## 🔌 Wiring Pinout

| Component | Arduino Nano Pin | Notes |
| :--- | :--- | :--- |
| RFID-RC522 {MFRC522 Chip} `SDA` | `A2` | Connection |
| RFID-RC522 {MFRC522 Chip} `SCK` | `D13` | SPI Connection |
| RFID-RC522 {MFRC522 Chip} `MOSI` | `D11` | SPI Connection |
| RFID-RC522 {MFRC522 Chip} `MISO` | `D12` | SPI Connection |
| RFID-RC522 {MFRC522 Chip} `IRQ` | `Not Connected` | Leave Disconnected |
| RFID-RC522 {MFRC522 Chip} `GND` | `Ground` | GND |
| RFID-RC522 {MFRC522 Chip} `RST` | `A1` | Connection |
| RFID-RC522 {MFRC522 Chip} `3.3V` | `3V3` | Power |
| I2C LCD `GND` | `GND` | Ground |
| I2C LCD `VCC` | `5V` | Power |
| I2C LCD `SDA` | `A4` | I2C Connection |
| I2C LCD `SCL` | `A5` | I2C Connection |
| Red LED Anode `+` | `D0` | Connect through 220Ω resistor |
| Red LED Cathode `-` | `GND` | Ground |
| Green LED Anode `+` | `D1` | Connect through 220Ω resistor |
| Green LED Cathode `-` | `GND` | Ground |
| Keypad Pin 1 | `D9` | Connection |
| Keypad Pin 2 | `D8` | Connection |
| Keypad Pin 3 | `D7` | Connection |
| Keypad Pin 4 | `D6` | Connection |
| Keypad Pin 5 | `D5` | Connection |
| Keypad Pin 6 | `D4` | Connection |
| Keypad Pin 7 | `D3` | Connection |
| Keypad Pin 8 | `D2` | Connection |
| Servo `+` | `5V` | Power |
| Servo `-` | `GND` | Ground |
| Servo Signal `SIG` | `D10` | Connection |
| Passive Buzzer `+` | `A3` | Connection |
| Passive Buzzer `-` | `GND` | Ground |

### Schematic

Below is the schematic:

[![Schematic](Schematic.png)](Schematic.png)

*Schematic coming soon*

## 🔗 Wokwi Simulation
Try the interactive simulation of the project here:

[Open in Wokwi](https://wokwi.com/projects/480190708201797633)

---
## 🖼️ Project Photo

See the project (may have some issues viewing it on desktop):

[Click here](Arduino_Sentinel_Image.png)

## 🎥 Video Demonstration

Watch the project in action + an explanation of the build:

[▶ Watch the Video](https://www.youtube.com/watch?v=BUZ7ee5yjA0)

---

## 📁 Repository Contents

- `Arduino_Sentinel.ino` — Arduino source code
- `README.md` — Project documentation
- `LICENSE` — Apache License 2.0
- `Arduino_Sentinel_Image.png` — Project photo
- `Arduino_Sentinel.png` — Wiring Diagram 
- `Schematic.png` — Coming Soon!

---

## 🛠️ Components Used

- Arduino Nano Board
- Passive Buzzer
- LEDs
- Resistors
- I2C LCD
- 4x4 Membrane Switch (Keypad)
- RFID-RC522 {MFRC522 Chip}
- Servo
- Power MB V2 + 9V Battery
- Jumper wires

---

## 💡 What I Learned

I learned to use the 4x4 Membrane Switch (keypad) and learned to incorporate it into security systems.

---

## 📜 License

This project is licensed under the Apache License 2.0.
