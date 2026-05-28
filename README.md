# User Configurable Medicine Reminder System

Embedded C project using the **LPC2148 ARM7 Microcontroller** to implement a **real-time medicine reminder system**. The system allows users to configure medicine timings through a **4x4 matrix keypad** and generates alerts using an **LCD display** and **buzzer notification**.

---

## Block Diagram

<p align="center">
  <img src="images/block_diagram.png" alt="Block Diagram" width="800">
</p>

---

## Overview

This project implements a **real-time medicine reminder system** using the LPC2148 ARM7 microcontroller. The built-in **RTC (Real Time Clock)** continuously monitors the current time and compares it with user-configured medicine schedules.

When the configured medicine time matches the current time, the system generates an alert using a **buzzer/LED** and displays reminder information on the **LCD**.

The system supports **menu-driven configuration**, **interrupt-based control**, and **multiple medicine reminders**.

---

## Working Principle

1. RTC continuously updates the current time.
2. User configures medicine timings through the keypad.
3. System compares RTC time with stored schedules.
4. When a match occurs, an alert is triggered.
5. LCD displays reminder message and buzzer activates.
6. User acknowledges the alert and system resets for the next reminder.

---

## Features

* RTC based monitoring
* User configurable medicine schedules
* 16x2 LCD display interface
* 4x4 Matrix keypad input
* Buzzer / LED alert notification
* Interrupt based control (EINT0 / EINT1)
* Menu-driven system
* Timeout protection
* Multiple medicine support

---

## Hardware Components

* LPC2148 ARM7 Microcontroller
* 16x2 LCD Display
* 4x4 Matrix Keypad
* RTC Module
* Buzzer / LED
* Push Buttons
* Power Supply

---

## Software Tools

* Embedded C
* Keil uVision
* Flash Magic

---

## Project Structure

```text
USER-CONFIGURABLE-MEDICINE-REMAINDER-SYSTEM/
│
├── src/
├── drivers/
├── config/
├── docs/
├── tests/
├── images/
│   └── block_diagram.png
│
├── README.md
└── Makefile
```

---

## Author

**Shiva Kumar**
Embedded Systems | Embedded C | LPC2148 | ARM7 | Microcontrollers

---

Feel free to contribute, raise issues, or suggest improvements.
