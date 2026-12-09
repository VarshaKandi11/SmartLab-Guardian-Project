# SmartLab Guardian
### Secure and Automated Laboratory Control System

![Platform](https://img.shields.io/badge/MCU-LPC2148%20(ARM7)-blue)
![Language](https://img.shields.io/badge/Language-Embedded%20C-green)
![IDE](https://img.shields.io/badge/IDE-Keil%20uVision-orange)
![Status](https://img.shields.io/badge/Status-Working%20on%20hardware-brightgreen)

SmartLab Guardian is a password-protected, time-restricted laboratory control system built on the NXP **LPC2148 (ARM7)** microcontroller. Only authorised users can enter the lab, devices can be switched from the keypad or a TV remote, and a hardware emergency switch shuts everything down instantly.

> Project brief provided by **Vector India**.

---

## Table of Contents
1. [Project Overview](#1-project-overview)
2. [Objectives](#2-objectives)
3. [Key Features](#3-key-features)
4. [Hardware Requirements](#4-hardware-requirements)
5. [Software Requirements](#5-software-requirements)
6. [Hardware Connections](#6-hardware-connections)
7. [System Block Diagram](#7-system-block-diagram)
8. [Working Principle](#8-working-principle)
9. [Build and Execution Instructions](#9-build-and-execution-instructions)
10. [Testing and Results](#10-testing-and-results)
11. [Challenges Faced and Solutions](#11-challenges-faced-and-solutions)
12. [Future Enhancements](#12-future-enhancements)
13. [Project Repository Structure](#13-project-repository-structure)
14. [Author](#14-author)

---

## 1. Project Overview

Laboratories contain equipment that should only be operated by authorised people, during permitted hours, and must be shut down immediately in a hazard. SmartLab Guardian addresses all three needs in a single embedded system:

- **Who** can use the lab: a keypad password with limited attempts and a lockout.
- **When** the lab can be used: access is allowed only inside configured operating hours, checked against the real-time clock (RTC).
- **How** it is controlled: two laboratory devices (Device 1 and Device 2) are toggled from the keypad or a TV remote.
- **What happens in danger**: an emergency switch handled by an external interrupt turns all devices off and sounds the buzzer.

The firmware is written in modular Embedded C (separate `.c`/`.h` files per peripheral), with line-by-line comments so it can be studied and extended easily.

## 2. Objectives

- Design a secure access-control system using a keypad password with a limited number of attempts.
- Restrict lab usage to a configurable operating-hours window using the on-chip RTC.
- Control two laboratory devices through a keypad and an IR (TV) remote.
- Provide an interrupt-driven emergency shutdown with an audible alarm.
- Allow the date and time to be corrected on the device itself through an RTC-edit interrupt.
- Write clean, modular, well-commented, industry-style Embedded C.

## 3. Key Features

| Feature | Description |
|---|---|
| Password authentication | 4-digit password (default `1234`, set in `config.h`), digits masked as `*` on the LCD |
| Limited attempts and lockout | 3 tries, remaining tries shown on screen; a wrong 3rd attempt locks input for 10 s with buzzer beeps |
| Operating-hours control | Access only between 09:00 and 17:00 (configurable). Outside hours: "ACCESS DENIED / OUTSIDE HOURS". If the lab closes during a session, devices turn off and the user is logged out |
| Device control | Device 1 and Device 2 (LEDs) toggled with keypad keys `1` / `2` or TV remote keys `1` / `2` |
| IR remote | TSOP1738 receiver, RC5 protocol decoded in software, with toggle-bit filtering of held keys |
| Emergency shutdown (EINT0) | Instantly switches all devices off and turns the buzzer on; system stays in emergency until RESET |
| RTC edit (EINT1) | Edit time and date with cursor movement, input validation (including leap years), save or cancel |
| Real-time clock | Date and time shown on the LCD; the RTC keeps running while editing |
| Audio feedback | Buzzer beeps for access granted, denied, lockout and lab closed |
| Configurable design | Pins, password, lab hours, remote codes and active levels all live in `config.h` |
| Modular code | One module per peripheral/feature with a main state machine |

## 4. Hardware Requirements

| Component | Details |
|---|---|
| Development board | Vector Advanced Development Board for ARM7 (Series 1.1) |
| Microcontroller | NXP LPC2148 (ARM7TDMI-S), 12 MHz crystal, CCLK = 60 MHz, PCLK = 15 MHz |
| Display | JHD 162A, 16x2 character LCD (HD44780 compatible) |
| Input | 4x4 matrix keypad |
| IR receiver | TSOP1738 (38 kHz) |
| Remote | Any RC5 (Philips) protocol TV remote |
| Outputs | 2 LEDs (Device 1, Device 2), buzzer |
| Switches | 2 push buttons (emergency, RTC edit) |
| RTC | On-chip RTC with battery backup on the board |
| Programming | USB-to-serial cable (UART0 ISP) |

## 5. Software Requirements

| Tool | Purpose |
|---|---|
| Keil uVision (MDK-ARM) | Editing, compiling and building the project (ARM7 / LPC2148 device) |
| Flash Magic | Programming the generated `.hex` file into the LPC2148 over UART |
| LPC21xx.h | Register definitions (shipped with Keil) |
| Git / GitHub | Version control |

## 6. Hardware Connections

![Circuit Connection Diagram](docs/images/circuit_connection_diagram.png)

Pin assignments are taken from the source files (`config.h`, `lcd_defines.h`, `kpm_defines.h`, `interrupt_defines.h`).

| Peripheral | LPC2148 Pin | Notes |
|---|---|---|
| LCD data D0-D7 | P0.8 - P0.15 | 8-bit mode |
| LCD RS | P0.16 | Register select |
| LCD RW | P0.17 | Read/Write |
| LCD EN | P0.18 | Enable |
| Keypad rows | P1.16 - P1.19 | Outputs |
| Keypad columns | P1.20 - P1.23 | Inputs |
| Emergency switch | P0.1 (EINT0) | Falling-edge interrupt |
| RTC edit switch | P0.3 (EINT1) | Falling-edge interrupt |
| TSOP1738 OUT | P0.4 | Input |
| Buzzer | P0.5 | Active high |
| Device 1 (LED) | P1.28 | `DEV1_PIN` in `config.h` |
| Device 2 (LED) | P1.29 | `DEV2_PIN` in `config.h` |

**Keypad key roles**

| Key | Function |
|---|---|
| `0` - `9` | Password digits / time and date digits |
| `D` | Enter / confirm / save |
| `C` | Backspace / cancel / logout |
| `A` / `B` | Cursor left / right (RTC edit) |
| `1` / `2` | Toggle Device 1 / Device 2 |

> Before programming, check the LED and buzzer active levels (`DEV_ACTIVE_LOW`, `BUZZER_ACTIVE_HIGH`) against your board wiring.

## 7. System Block Diagram

The LPC2148 is the central processing unit. It receives inputs from the keypad, the emergency and RTC-edit switches and the IR receiver, and drives the LCD, the two device LEDs and the buzzer.

![System Block Diagram](docs/images/system_block_diagram.png)

**Firmware state machine**

```mermaid
stateDiagram-v2
    [*] --> Splash
    Splash --> Login: Splash and time screen
    Login --> Login: Wrong password / lockout / outside hours
    Login --> Active: Correct password and lab open
    Active --> Login: Logout (C) or lab closes
    Login --> Emergency: EINT0
    Active --> Emergency: EINT0
    Emergency --> Emergency: Stays until RESET
```

## 8. Working Principle

1. **Start-up.** The system initialises the clock (PLL to 60 MHz), devices (both OFF), buzzer, LCD, keypad, IR input, RTC and interrupts. The LCD shows the splash screen "SMART LAB GUARDIAN / SECURE+AUTOMATED LAB CONTROL SYS", then the current date and time.
2. **Login state.** The user enters the 4-digit password; digits appear as `*`. `D` confirms, `C` deletes the last digit. The screen shows the tries left. After 3 wrong attempts, input is locked for 10 seconds.
3. **Operating-hours check.** A correct password is accepted only if the RTC time is within `LAB_OPEN` to `LAB_CLOSE`. Otherwise the LCD shows "ACCESS DENIED / OUTSIDE HOURS" and the open hours.
4. **Active state.** After "ACCESS GRANTED" the LCD shows `D1:xxx D2:xxx`. Devices are toggled with keypad keys `1`/`2`, or with keys `1`/`2` on the TV remote. Pressing `C` logs out and turns the devices off. If the lab closes during the session, devices are switched off and the user is logged out automatically.
5. **IR remote decoding.** The TSOP1738 output idles HIGH. A falling edge marks the start of an RC5 frame. The firmware samples the 14-bit frame (1.778 ms per bit) with microsecond delays, extracts address, command and toggle bit, and ignores repeats of a held key. The remote works only while a user is logged in.
6. **Emergency (EINT0).** The ISR masks its own interrupt, sets a latch, turns all devices OFF and the buzzer ON immediately, then raises a flag. The main loop shows "!!!EMERGENCY!!! ALL DEVICES OFF". Keypad, remote and the other switch are ignored. A RESET restarts the system.
7. **RTC edit (EINT1).** The ISR only sets a flag, so no delay or LCD work happens inside the interrupt. The main loop asks for the password (unless already logged in), then opens the editor. Digits overwrite at the cursor, `A`/`B` move it, `D` validates and saves (invalid dates are rejected), `C` exits without saving. The hardware RTC keeps running during editing.

**Design decisions:** ISRs are kept very short (flags and latches only), emergency is latched so switch bounce cannot undo the shutdown, and `Dev_Set()` refuses to switch a device ON while the emergency latch is set.

## 9. Build and Execution Instructions

### Build (Keil uVision)
1. Create a new uVision project and select the device **NXP LPC2148**. Add the startup file when asked.
2. Add all `.c` files from this repository to the project target.
3. Add the project folder to the include path (Options for Target > C/C++ > Include Paths).
4. Enable **Create HEX File** (Options for Target > Output).
5. Review `config.h`: password, lab hours, active levels, default date and time.
6. Build the target (`F7`) and confirm there are no errors.

### Flash (Flash Magic)
1. Connect the board to the PC through the UART0 ISP cable.
2. Open Flash Magic and select device **LPC2148**, the correct COM port, baud rate 9600 and oscillator 12 MHz.
3. Select the generated `.hex` file, tick **Erase blocks used by Hex file**, and click **Start**.
4. Reset the board.

### Run
1. The splash screen appears, then the date and time.
2. Enter the password (default `1234`) and press `D`.
3. Use keypad or remote keys `1` / `2` to toggle the devices.
4. Press the emergency switch to test shutdown, or the RTC edit switch to change the time.

> **First-time RTC setup:** to load the default time from `config.h` once, set `RTC_FORCE_DEFAULT` to `1`, flash, then set it back to `0` and flash again.

## 10. Testing and Results

All tests were done on the Vector ARM7 development board.

| # | Test | Expected behaviour | Result |
|---|---|---|---|
| 1 | Power-up | Splash screen, then date and time | Pass |
| 2 | Correct password inside lab hours | "ACCESS GRANTED", device status screen | Pass |
| 3 | Wrong password | "WRONG x, 1 TRY LEFT" style message, tries decrease | Pass |
| 4 | 3 wrong attempts | Lockout countdown for 10 s with beeps | Pass |
| 5 | Short password (fewer than 4 digits) | "ENTER 4 DIGITS!" message | Pass |
| 6 | Correct password outside lab hours | "ACCESS DENIED / OUTSIDE HOURS", shows open hours | Pass |
| 7 | Keypad toggle `1` / `2` | D1 / D2 LED toggles and LCD status updates | Pass |
| 8 | IR remote keys `1` / `2` | D1 / D2 toggle once per key press (no repeat while held) | Pass |
| 9 | Remote before login | Ignored | Pass |
| 10 | Logout with `C` | Devices OFF, back to login | Pass |
| 11 | Emergency switch (any state) | Devices OFF, buzzer ON, emergency screen, input ignored | Pass |
| 12 | RTC edit | Cursor moves, invalid date rejected, valid time saved | Pass |
| 13 | RTC retention | Time is kept across resets (battery backup) | Pass |

**Result:** every feature in the table works on the hardware with the 16x2 LCD, the project's keypad table and the TV remote.

<!-- Add photos: ![Splash screen](docs/images/splash.jpg) ![Active screen](docs/images/active.jpg) ![Emergency](docs/images/emergency.jpg) -->

## 11. Challenges Faced and Solutions

| Challenge | Solution |
|---|---|
| Reference code assumed a 20x4 LCD but the kit has a 16x2 JHD 162A | Redesigned every screen to fit 16 columns x 2 lines |
| Keypad characters did not match the physical keypad | Edited the key lookup table (`kpmLUT` in `kpm.c`) to the board's layout |
| LEDs and switches on the board are active low | Made output levels configurable (`DEV_ACTIVE_LOW`, `BUZZER_ACTIVE_HIGH`) and wrote all device access through `device.c` |
| Reliable RC5 decoding on the TSOP1738 | Used software decoding that re-synchronises on the mid-bit transition of every bit and samples a quarter bit later, with toggle-bit filtering |
| Switch bounce on interrupt inputs | Emergency is latched and its VIC channel disabled after the first event; the RTC-edit channel is masked while handled and re-enabled after 200 ms |
| Long operations blocking emergency response | No delays inside ISRs; IR decoding and UI waits exit early when an interrupt flag is raised |
| Devices could be switched ON during an emergency | `Dev_Set()` rejects ON commands while the emergency latch is set |
| Wrong RTC time on first power-up | `RTC_FORCE_DEFAULT` loads the default time once, plus an on-device RTC editor |
| Hard-coded values scattered around the code | Moved pins, password, hours and remote codes into `config.h` |

## 12. Future Enhancements

- Make the emergency buzzer sound for a fixed number of seconds and then stop, while keeping the system in the emergency state.
- Store the password in on-chip flash or external EEPROM so it can be changed from the keypad.
- Add multiple users with separate passwords and a login log with timestamps.
- Replace LEDs with relays and drivers to switch real laboratory equipment.
- Add a GSM or Wi-Fi module for remote alerts and monitoring.
- Add RFID or fingerprint authentication as a second factor.
- Add temperature, gas or smoke sensors that trigger the emergency state automatically.
- Use Timer-based RC5 decoding and a hardware timer for non-blocking delays.
- Add a UART debug log.

## 13. Project Repository Structure

```
SMARTLAB_GUARDIAN/
├── main.c               # System init and state machine (Login / Active / Emergency)
├── config.h             # Pins, password, lab hours, RTC defaults, remote codes
├── types.h              # Common data types (u8, u16, u32 ...)
├── defines.h            # Bit / byte / nibble manipulation macros
├── system.c / .h        # PLL and peripheral clock setup (60 MHz / 15 MHz)
├── delay.c / .h         # Software delays (us / ms)
├── lcd.c / .h           # 16x2 LCD driver
├── lcd_defines.h        # LCD commands and pin definitions
├── kpm.c / .h           # 4x4 keypad driver
├── kpm_defines.h        # Keypad pin definitions
├── ui.c / .h            # All LCD screens and key polling
├── auth.c / .h          # Password entry, verification, try counter, lockout
├── scheduler.c / .h     # Lab operating-hours check
├── device.c / .h        # Device 1 / Device 2 control with emergency interlock
├── buzzer.c / .h        # Buzzer control and beep patterns
├── ir.c / .h            # TSOP1738 RC5 frame decoder
├── remote.c / .h        # Remote command handling
├── interrupt.c / .h     # EINT0 (emergency) and EINT1 (RTC edit) ISRs
├── interrupt_defines.h  # Interrupt pin and VIC channel definitions
├── rtc.c / .h           # RTC init, read/write, validation
├── rtc_editor.c / .h    # On-device date/time editor
├── docs/
│   └── images/          # System block diagram and circuit connection diagram
├── .gitignore           # Keil build outputs ignored
└── README.md
```

## 14. Author

**Your Name**
Your Branch / Institute
Email: your.email@example.com
GitHub: [@your-username](https://github.com/your-username)
LinkedIn: your-linkedin-link

Project brief by **Vector India**.

---

*If you found this project useful, please star the repository.*
