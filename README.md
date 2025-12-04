RFID Access Control System using Arduino

A simple yet effective RFID-based authentication system built using the MFRC522 RFID module and Arduino.
The system reads RFID card UIDs, verifies whether they are authorized or unauthorized, and provides real-time feedback using LEDs and a buzzer.

🔧 Features

RFID card detection using MFRC522 over SPI

UID extraction and comparison with authorized list

Real-time access feedback:

Green LED + short beep → Authorized

Red LED + long beep → Unauthorized / Wrong card

Clear decision-making logic

Stable RFID operation using PICC halt and anti-collision handling

Clean and modular code structure

🧰 Hardware Used

Arduino Uno (or compatible board)

MFRC522 RFID Reader

RFID Tag & Card

Active Buzzer

Green LED + 220Ω resistor

Red LED + 220Ω resistor

Jumper wires

🔌 Wiring Diagram (Text Version)
RFID (MFRC522) → Arduino UNO
RFID Pin	Arduino Pin
SDA	D10
SCK	D13
MOSI	D11
MISO	D12
RST	D9
3.3V	3.3V
GND	GND
LEDs & Buzzer
Component	Arduino Pin
Green LED (+)	D7
Red LED (+)	D8
Buzzer (+)	D6
All (-)	GND
📟 How It Works

The MFRC522 reads the UID of the scanned RFID card or tag.

UID is converted into a readable hexadecimal string.

If UID matches the authorized list → Access Granted

Otherwise → Access Denied

LEDs and buzzer provide immediate feedback.

🧾 Code (Main Arduino Sketch)

The full working code is included in the repository under
src/RFID_Access_Control.ino

(You can paste the code here OR include it as a separate file.)

🗂 Project Structure
RFID-Access-Control-System-Arduino/
│
├── src/
│   └── RFID_Access_Control.ino
│
├── README.md
└── images/ (optional for wiring diagram photos)

▶ Getting Started
1. Install Required Libraries

Use Arduino Library Manager to install:

MFRC522

SPI (already included with Arduino IDE)

2. Upload Code

Select Arduino UNO

Choose correct COM port

Upload the .ino file

3. Open Serial Monitor

Set baud rate to 115200

Scan card and observe logs

🧪 Demo Output

Example Serial Monitor messages:

RFID Access System Ready
Scan a tag...
UID: 4D065006
-> AUTHORIZED ACCESS

UID: FA692B06
-> UNAUTHORIZED - NO ENTRY

📌 Future Improvements (Optional)

Add OLED display for on-screen messages

Store UIDs in EEPROM

Add SD card logging for attendance

Control relay/door lock for real-world systems

Add WiFi logging using ESP32/ESP8266
