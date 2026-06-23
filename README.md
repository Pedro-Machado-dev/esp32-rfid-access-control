# ESP32 RFID Access Control

ESP32-based RFID access control system developed to manage authorized cards, control a relay output and display system information using an LCD display and RTC module.

The system uses an RFID reader to identify cards, stores authorized UIDs in EEPROM memory and allows the use of a master card to enter administrator mode. In administrator mode, cards can be added or removed from the system. The LCD display shows the machine identification, date, time and access status.

## Project Status

This project was developed as part of a technical/academic project using ESP32, RFID, LCD display, RTC module, EEPROM storage and relay control.

The current version contains the main access control logic and code organization, but it has not been recently tested on physical hardware after the latest code adjustments.

## Features

* RFID-based access control
* Master card configuration
* Administrator mode for adding and removing cards
* EEPROM storage for registered card UIDs
* Relay control for locking and unlocking
* LCD 20x4 display for system messages
* RTC DS3231 module for date and time display
* EEPROM reset using a physical button
* Access granted and access denied messages
* Blocking and unlocking status shown on the LCD

## Hardware Components

* ESP32
* MFRC522 RFID reader
* RFID cards or tags
* LCD 20x4 with I2C module
* RTC DS3231 module
* Relay module
* Push button for EEPROM reset
* Jumper wires
* External load or locking mechanism connected to the relay

## Technologies and Libraries

* Arduino IDE
* ESP32
* C/C++
* SPI
* Wire
* EEPROM
* MFRC522
* LiquidCrystal_I2C
* RTClib

## Pin Configuration

| Component           | ESP32 Pin |
| ------------------- | --------- |
| Relay               | GPIO 33   |
| EEPROM reset button | GPIO 14   |
| RFID SS/SDA         | GPIO 5    |
| RFID RST            | GPIO 2    |
| Function input      | GPIO 27   |
| Failure input       | GPIO 26   |

The LCD and RTC modules use I2C communication.

## How It Works

When the system starts, it checks whether a master card has already been configured in EEPROM memory.

If no master card is found, the system waits for the first RFID card to be scanned. This card is then stored as the master card and is used to access administrator mode.

In normal operation, when a registered card is scanned, the relay output is activated or deactivated, changing the system status between locked and unlocked.

If an unknown card is scanned, the LCD displays an access denied message and the relay remains locked.

## Administrator Mode

The master card is used to enter administrator mode.

Inside administrator mode:

* Scanning an unknown card adds it to EEPROM memory
* Scanning an already registered card removes it from EEPROM memory
* Scanning the master card again exits administrator mode

This allows card management without needing to reprogram the ESP32.

## EEPROM Storage

The system uses EEPROM memory to store:

* The number of registered cards
* The master card UID
* Authorized card UIDs

The EEPROM reset button can be held during startup or operation to erase stored access data and allow the system to be reconfigured.

## LCD Display Information

The LCD display shows:

* Project/system name
* Machine identification
* Date and time from the RTC module
* Lock status
* Administrator mode status
* Card added or removed messages
* Access denied messages

## How to Use

1. Upload the code to the ESP32 using the Arduino IDE.
2. Connect the RFID reader, LCD display, RTC module, relay and reset button according to the pin configuration.
3. Start the system.
4. If no master card is configured, scan a card to register it as the master card.
5. Use the master card to enter administrator mode.
6. Scan cards to add or remove them from EEPROM memory.
7. Scan the master card again to exit administrator mode.
8. Use registered cards to lock or unlock the system.

## Repository Structure

```text
esp32-rfid-access-control/
├── esp32_rfid_access_control.ino
└── README.md
```

## Future Improvements

* Add a complete wiring diagram
* Add photos of the physical prototype
* Improve LCD screen transitions
* Add support for 7-byte RFID UIDs
* Add buzzer feedback for access granted or denied
* Add status LEDs for operation and failure indication
* Improve EEPROM management and card storage limits
* Add documentation for real-world installation

## About the Project

This project was designed as an access control prototype, combining embedded systems, RFID identification, persistent memory storage, real-time clock information and relay-based output control.

It demonstrates practical concepts of hardware integration, digital control, user authentication, embedded programming and system state management.
