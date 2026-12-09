# SmartLab Guardian
### Secure and Automated Laboratory Control System

![Platform](https://img.shields.io/badge/MCU-LPC2148%20(ARM7)-blue)
![Language](https://img.shields.io/badge/Language-Embedded%20C-green)
![IDE](https://img.shields.io/badge/IDE-Keil%20uVision-orange)

SmartLab Guardian is a Embedded-based password-protected, time-restricted laboratory control system built on the NXP **LPC2148 (ARM7)** microcontroller. Only authorised users can enter the lab, devices can be switched from a TV remote, and a hardware emergency switch shuts everything down instantly.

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
14. [Project Demonstration](#14-project-demonstration)

---

## 1. Project Overview

Laboratories contain equipment that should only be operated by authorised people, during permitted hours, and must be shut down immediately in a hazard. SmartLab Guardian addresses all three needs in a single embedded system:

- **Who** can use the lab: a keypad password with limited attempts and a lockout.
- **When** the lab can be used: access is allowed only inside configured operating hours, checked against the real-time clock (RTC).
- **How** it is controlled: two laboratory devices (Device 1 and Device 2) are toggled from a TV remote.
- **What happens in danger**: an emergency switch handled by an external interrupt turns all devices off and sounds the buzzer.

## 2. Objectives

- Design a secure access-control system using a keypad password with a limited number of attempts.
- Restrict lab usage to a configurable operating-hours window using the on-chip RTC.
- Control two laboratory devices through an IR (TV) remote.
- Provide an interrupt-driven emergency shutdown with an audible alarm.
- Allow the date and time to be corrected on the device itself through an RTC-edit interrupt.
- Write clean, modular, well-commented, industry-style Embedded C.

## 3. Key Features

| Feature | Description |
|---|---|
| Password authentication | 4-digit password (default `1234`, set in `config.h`), digits masked as `*` on the LCD |
| Limited attempts and lockout | 3 tries, remaining tries shown on screen; a wrong 3rd attempt locks input for 10 s with buzzer beeps |
| Operating-hours control | Access only between 09:00 and 17:00 (configurable). Outside hours: "ACCESS DENIED / OUTSIDE HOURS". If the lab closes during a session, devices turn off and the user is logged out |
| Device control | Device 1 and Device 2 (LEDs) toggled with TV remote keys `1` / `2` |
| IR remote | TSOP1738 receiver, RC5 protocol decoded in software, with toggle-bit filtering of held keys |
| Emergency shutdown (EINT0) | Instantly switches all devices off and turns the buzzer on; system stays in emergency until RESET |
| RTC edit (EINT1) | Edit time and date with cursor movement, input validation (including leap years), save or cancel |
| Real-time clock | Date and time shown on the LCD; the RTC keeps running while editing |
| Audio feedback | Buzzer beeps for access granted, denied, lockout and lab closed |
| Configurable design | Pins, password, lab hours, remote codes and active levels all live in `config.h` |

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
| Embedded C | Source Code |
| Proteus | For simulation |

## 6. Hardware Connections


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

> Before programming, check the LED and buzzer active levels (`DEV_ACTIVE_LOW`, `BUZZER_ACTIVE_HIGH`) against your board wiring.

## 7. System Block Diagram

The LPC2148 is the central processing unit. It receives inputs from the keypad, the emergency and RTC-edit switches and the IR receiver, and drives the LCD, the two device LEDs and the buzzer.

<img width="1920" height="1099" alt="system_block_diagram" src="https://github.com/user-attachments/assets/0ebe7db8-a0e5-4637-b694-54fca9d00720" />


## 8. Working Principle

1. **Start-up.** The system initialises the clock (PLL to 60 MHz), devices (both OFF), buzzer, LCD, keypad, IR input, RTC and interrupts. The LCD shows the splash screen "SMART LAB GUARDIAN / SECURE+AUTOMATED LAB CONTROL SYS", then the current date and time.
2. **Login state.** The user enters the 4-digit password; digits appear as `*`. `D` confirms, `C` deletes the last digit. The screen shows the tries left. After 3 wrong attempts, input is locked for 10 seconds.
3. **Operating-hours check.** A correct password is accepted only if the RTC time is within `LAB_OPEN` to `LAB_CLOSE`. Otherwise the LCD shows "ACCESS DENIED / OUTSIDE HOURS" and the open hours.
4. **Active state.** After "ACCESS GRANTED" the LCD shows `D1:xxx D2:xxx`. Devices are toggled with keys `1`/`2` on the TV remote. Pressing `C` logs out and turns the devices off. If the lab closes during the session, devices are switched off and the user is logged out automatically.
5. **IR remote decoding.** The TSOP1738 output idles HIGH. A falling edge marks the start of an RC5 frame. The firmware samples the 14-bit frame (1.778 ms per bit) with microsecond delays, extracts address, command and toggle bit, and ignores repeats of a held key. The remote works only while a user is logged in.
6. **Emergency (EINT0).** The ISR masks its own interrupt, sets a latch, turns all devices OFF and the buzzer ON immediately, then raises a flag. The main loop shows "!!!EMERGENCY!!! ALL DEVICES OFF". Keypad, remote and the other switch are ignored. A RESET restarts the system.
7. **RTC edit (EINT1).** The ISR only sets a flag, so no delay or LCD work happens inside the interrupt. The main loop asks for the password (unless already logged in), then opens the editor. Digits overwrite at the cursor, `A`/`B` move it, `D` validates and saves (invalid dates are rejected), `C` exits without saving. The hardware RTC keeps running during editing.

## 9. Build and Execution Instructions

### Step 1: Hardware Setup
- Connect the LPC2148 development board with the LCD, keypad, TSOP1738 receiver, LEDs, buzzer and the two switches.
- Follow the [hardware connection table](#6-hardware-connections) (LCD on P0.8 - P0.18, keypad on P1.16 - P1.23, IR on P0.4, buzzer on P0.5, LEDs on P1.28 / P1.29, EINT0 on P0.1, EINT1 on P0.3).
- Ensure a proper power supply (USB or adapter) and a common ground between the board and the TSOP1738.

### Step 2: Software Setup
- Install Keil µVision (MDK-ARM) with LPC2148 device support.
- Create a new project, select **NXP LPC2148** as the target microcontroller and add the startup file when asked.
- Copy the project source files into the project folder.
- Add all required `.c` files to the Keil project and add the folder to the include path.
- Review `config.h` (password, lab hours, active levels, default date and time).

### Step 3: Compile the Program
- Build the project in Keil µVision.
- Resolve any compilation errors or warnings.
- Enable **Create HEX File** (Options for Target > Output) and generate the HEX file.

### Step 4: Flash the Microcontroller
- Connect the LPC2148 board to the PC through UART0 (serial / USB-to-serial cable).
- Put the board into programming mode (ISP switch to **LOAD**) and press RESET.
- Open Flash Magic and select the device **LPC2148**, the correct COM port, baud rate 9600 and oscillator frequency 12 MHz.
- Browse to the generated HEX file, tick **Erase blocks used by Hex file**, and click **Start** to program it.

### Step 5: Execute the Project
- Switch the development board to execution mode (ISP switch to **EXE**).
- Reset the board.
- Observe the LCD: the splash screen, then the date and time, then the login screen (`ENTER PWD:`).
- Enter the correct password (default `1234`) and press `D`, then test the system functionalities:
  - Toggle Device 1 / Device 2 with remote keys `1` / `2`.
  - Press the RTC edit switch (EINT1) to change the time and date.
  - Press the emergency switch (EINT0) to check that all devices turn off and the buzzer sounds.
  - Press `C` to log out.

## 10. Testing and Results

All tests were done on the Vector ARM7 development board.

| # | Test | Expected behaviour |
|---|---|---|
| 1 | Power-up | Splash screen, then date and time |
| 2 | Correct password inside lab hours | "ACCESS GRANTED", device status screen | 
| 3 | Wrong password | "WRONG x, 1 TRY LEFT" style message, tries decrease |
| 4 | 3 wrong attempts | Lockout countdown for 10 s with beeps |
| 5 | Short password (fewer than 4 digits) | "ENTER 4 DIGITS!" message |
| 6 | Correct password outside lab hours | "ACCESS DENIED / OUTSIDE HOURS", shows open hours |
| 7 | IR remote keys `1` / `2` | D1 / D2 toggle once per key press |
| 8 | Remote before login | Ignored |
| 9 | Logout with `C` | Devices OFF, back to login |
| 10 | Emergency switch (any state) | Devices OFF, buzzer ON, emergency screen, input ignored |
| 11 | RTC edit | Cursor moves, invalid date rejected, valid time saved |
| 12 | RTC retention | Time is kept across resets (battery backup) |

**Result:** every feature in the table works on the hardware with the 16x2 LCD, the project's keypad table and the TV remote.

<!-- Add photos: ![Splash screen](docs/images/splash.jpg) ![Active screen](docs/images/active.jpg) ![Emergency](docs/images/emergency.jpg) -->

## 11. Challenges Faced and Solutions

| Challenge | Solution |
|---|---|
| Keypad characters did not match the physical keypad | Edited the key lookup table (`kpmLUT` in `kpm.c`) to the board's layout |
| LEDs and switches on the board are active low | Made output levels configurable (`DEV_ACTIVE_LOW`, `BUZZER_ACTIVE_HIGH`) and wrote all device access through `device.c` |
| Reliable RC5 decoding on the TSOP1738 | Used software decoding that re-synchronises on the mid-bit transition of every bit and samples a quarter bit later, with toggle-bit filtering |
| Switch bounce on interrupt inputs | Emergency is latched and its VIC channel disabled after the first event; the RTC-edit channel is masked while handled and re-enabled after 200 ms |
| Long operations blocking emergency response | No delays inside ISRs; IR decoding and UI waits exit early when an interrupt flag is raised |
| Devices could be switched ON during an emergency | `Dev_Set()` rejects ON commands while the emergency latch is set |
| Wrong RTC time on first power-up | `RTC_FORCE_DEFAULT` loads the default time once, plus an on-device RTC editor |
| Hard-coded values scattered around the code | Moved pins, password, hours and remote codes into `config.h` |

## 12. Future Enhancements

- IoT Integration: Enable remote monitoring and control through a web dashboard.
- Data Logging: Maintain laboratory entry and device usage records.
- Multi user access: Add multiple users with separate passwords and a login log with timestamps.
- Mobile Application: Develop an application for real-time monitoring.
- RFID Authentication: Add RFID or fingerprint authentication as a second factor.
- Energy Monitoring: Monitor power consumption using voltage and current sensors.

## 13. Project Repository Structure

```
SMARTLAB_GUARDIAN/
│
├── README.md
├── Source_Code/
├── Circuit_Diagrams/
├── Project_Images/
├── Simulation/
└── Testing_Results/
```

## 14. Project Demonstration
- Circuit Diagram:
  
<img width="2080" height="871" alt="circuit_connection_diagram" src="https://github.com/user-attachments/assets/dc8f742e-cae3-4ee0-8388-a90c8113cac6" />


- Simulation:
  
<img width="948" height="748" alt="simulation_output" src="https://github.com/user-attachments/assets/3dda7575-cb51-4f66-bbdd-82f70b4fd39f" />


- Output Screenshots:
  
<img width="1599" height="899" alt="WhatsApp Image 2026-12-09 at 12 29 12 PM" src="https://github.com/user-attachments/assets/d5afcf7e-eff1-4514-b8cf-a78fabcdad01" />
<img width="1599" height="899" alt="WhatsApp Image 2026-12-09 at 12 29 13 PM" src="https://github.com/user-attachments/assets/353a5e7e-8f8b-4ae7-b9b6-82ddc3936ce4" />
<img width="1599" height="899" alt="WhatsApp Image 2026-12-09 at 12 29 13 PM (1)" src="https://github.com/user-attachments/assets/543d450f-b6c2-472f-af71-1deff2d4cd0a" />
<img width="1599" height="899" alt="WhatsApp Image 2026-12-09 at 12 29 13 PM (2)" src="https://github.com/user-attachments/assets/46375c7d-6597-4e32-b70b-c9c97caa7f26" />
<img width="1599" height="899" alt="WhatsApp Image 2026-12-09 at 12 29 14 PM" src="https://github.com/user-attachments/assets/fa05a4b9-3c71-4f56-aed5-b92623d40a54" />

## Author
**Varsha Kandi**

B.Tech - Electronics and Telecommunication Engineering

**Project Domain:** Embedded Systems| ARM7 | Embedded C | Hardware Interfacing | Automation.

---

