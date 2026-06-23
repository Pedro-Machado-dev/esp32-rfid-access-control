# ESP32 RFID Machine Access Control

ESP32-based RFID access control system developed to manage the power supply of a machine through a physical control box attached to the equipment.

The project was designed to improve operational safety by allowing only authorized and qualified professionals to enable or disable the machine. Using an RFID master card, the professional can release power to the machine, allowing it to operate normally. If any problem occurs, the professional can block the machine, cutting its operation through the relay control. If someone tries to access the system using an invalid card, the machine remains blocked.

## Project Purpose

The main objective of this project is to increase safety for both workers and the machine itself.

The system works as an authorization module between the operator and the machine power supply. Before the machine can operate, an authorized RFID card must be scanned. This helps prevent unauthorized use, reduces operational risks and allows a trained professional to quickly block the machine if needed.

## Project Status

This project was developed as part of a technical/academic project using ESP32, RFID, LCD display, RTC module, EEPROM storage and relay control.

The current version contains the main access control logic and code organization.

This project is a prototype and should not be considered a certified industrial safety system without proper validation, electrical protection, safety standards compliance and professional testing.

## Features

* RFID-based machine access control
* Master card configuration
* Administrator mode for card management
* EEPROM storage for authorized RFID cards
* Relay control to enable or disable the machine power supply
* LCD 20x4 display for system information
* RTC DS3231 module for date and time display
* Access granted and access denied messages
* Machine locked and unlocked status
* EEPROM reset using a physical button
* Invalid card detection and automatic blocking

## Hardware Components

* ESP32
* MFRC522 RFID reader
* RFID cards or tags
* LCD 20x4 with I2C module
* RTC DS3231 module
* Relay module
* Physical reset button
* Jumper wires
* Power supply
* Physical enclosure/control box
* Machine power control interface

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

The LCD display and RTC module use I2C communication.

## How It Works

When the system starts, it checks whether a master card has already been configured in EEPROM memory.

If no master card is configured, the first RFID card scanned is stored as the master card. This card is responsible for entering administrator mode and managing authorized cards.

In normal operation, the system waits for an RFID card to be scanned.

If the scanned card is authorized, the relay changes state and releases or blocks the machine power supply. When the machine is released, it can operate normally. When the machine is blocked, its operation is interrupted.

If an invalid card is scanned, the system denies access, displays an access denied message on the LCD and keeps the machine blocked.

## Administrator Mode

The master card is used to enter administrator mode.

Inside administrator mode:

* Scanning an unknown card adds it to EEPROM memory
* Scanning an already registered card removes it from EEPROM memory
* Scanning the master card again exits administrator mode

This allows authorized professionals to manage access cards without needing to reprogram the ESP32.

## Machine Safety Logic

The system was designed to act as a control layer for machine operation.

A qualified professional can use the master card or an authorized card to release the machine for use. If a problem occurs during operation, the system can block the machine by disabling the relay output.

This helps improve safety by preventing unauthorized operation and allowing controlled access to the equipment.

## EEPROM Storage

The system uses EEPROM memory to store:

* The number of registered cards
* The master card UID
* Authorized card UIDs

The EEPROM reset button can be held to erase stored access data and allow the system to be reconfigured.

## LCD Display Information

The LCD display shows:

* System/project name
* Machine identification
* Date and time from the RTC module
* Machine lock status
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
8. Use authorized cards to release or block the machine.
9. If an invalid card is scanned, the system denies access and keeps the machine blocked.

## Repository Structure

```text
esp32-rfid-access-control/
├── esp32_rfid_access_control.ino
└── README.md
```

## About the Project

This project was designed as a machine access control and safety prototype.

It combines embedded systems, RFID authentication, persistent memory storage, real-time clock information, LCD user feedback and relay-based machine power control.

The system demonstrates practical concepts of hardware integration, access authorization, machine control, embedded programming and operational safety.
