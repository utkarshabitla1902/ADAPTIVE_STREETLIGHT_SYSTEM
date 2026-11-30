# 🌃 ADAPTIVE STREETLIGHT SYSTEM
### Intelligent Streetlight Automation Using LPC2148 ARM7

<p align="center">
  <b>Embedded Systems | Embedded C | ARM7 Microcontroller</b>
</p>

---

## 📌 1. Project Overview

The Adaptive Streetlight System is an embedded system designed to automate streetlight operation based on real-time scheduling and surrounding light intensity.

The system uses the LPC2148 ARM7 microcontroller, a Internal Real-Time Clock (RTC), and an LDR sensor to control streetlight operation intelligently.

Users can configure streetlight ON/OFF timings and the LDR threshold through a keypad. A 16×2 LCD displays real-time information, sensor readings and streetlight status.

## 🎯 2. Project Objectives

- Automate streetlight operation using LPC2148 Internal RTC based scheduling.
- Monitor ambient light intensity using an LDR sensor.
- Convert analog sensor signals into digital values using ADC.
- Allow users to configure operating timings through a keypad.
- Display real-time information through an LCD.
- Reduce unnecessary streetlight operation.

## ✨ 3. Key Features

- LPC2148 Internal RTC based scheduling.
- Automatic light control using LDR intensity.
- User-configurable ON and OFF timings.
- Adjustable LDR threshold.
- RTC time configuration through keypad.
- LCD display for time, date, ADC reading and bulb status.
- Buzzer feedback for user operations and invalid inputs.
- Modular Embedded C programming.

## 🧠 4. System Architecture

The LPC2148 acts as the central controller and coordinates the input, processing and output sections.

**Input Section**
- LDR sensor
- Real-Time Clock
- Matrix keypad

**Processing Section**
- LPC2148 ARM7
- ADC
- Embedded C control logic

**Output Section**
- 16×2 LCD
- Streetlight output
- Buzzer

*System architecture diagram will be added in the docs folder.*

## ⚙️ 5. Working Principle

The system operates using two main conditions:

1. The RTC checks whether the current time falls within the user-configured streetlight operating schedule.
2. The ADC reads the LDR sensor value and compares it with the configured threshold.

The streetlight turns ON only when both conditions are satisfied.

**Streetlight ON Condition:**

`Schedule Active AND ADC Value >= LDR Threshold`

Otherwise, the streetlight remains OFF.

## 🔄 6. System Operation

1. Initialize the LPC2148 peripherals.
2. Initialize LCD, RTC, ADC, keypad and buzzer.
3. Read the current RTC time.
4. Check whether the user has requested the configuration menu.
5. Allow configuration of RTC time, streetlight ON/OFF timings and LDR threshold.
6. Check the RTC schedule in automatic mode.
7. Read the LDR value through ADC.
8. Compare the ADC reading with the configured threshold.
9. Control the streetlight output.
10. Display system information on the LCD and repeat continuously.

## 🛠️ 7. Hardware Components

| Component | Purpose |
|---|---|
| LPC2148 ARM7 | Main microcontroller |
| LDR Sensor | Ambient light sensing |
| RTC | Real-time clock and scheduling |
| 16×2 LCD | System information display |
| Matrix Keypad | User configuration |
| Buzzer | Audio feedback |
| LED / Streetlight Output | Lighting control |

## 💻 8. Software Requirements

- Keil µVision
- Embedded C
- LPC2148 device support
- Proteus (if used for simulation)

## 🔌 9. Hardware Connections

| Signal | LPC2148 Pin |
|---|---|
| LDR analog output | P0.28 / AD0.1 |
| Streetlight output | P0.0 |
| External interrupt button | P0.1 / EINT0 |
| Buzzer control | P1.24 |

LCD and keypad pin mappings will be documented after final verification.

## 📁 10. Repository Contents

- [source_code/](source_code/) – Embedded C source and header files.
- [hardware/](hardware/) – Circuit diagrams and hardware connections.
- [docs/](docs/) – System architecture and project documentation.
- [images/](images/) – Actual project photographs.
- [videos/](videos/) – Project demonstration video.
## 🧪 11. Testing and Validation

The following test cases will be documented with actual observations:

- RTC schedule active and LDR reading above threshold.
- RTC schedule active and LDR reading below threshold.
- RTC schedule inactive.
- LDR response under different lighting conditions.
- Keypad configuration and input validation.
- RTC time editing and saving.
- Streetlight output response.

## 📸 12. Project Demonstration

Actual hardware photographs, LCD output images and project demonstration video will be added here.

## 🚀 13. Future Improvements

- Wireless monitoring and control.
- Energy consumption monitoring.
- Multiple streetlight node management.
- IoT-based remote monitoring.

## 📚 14. Learning Outcomes

- ARM7 microcontroller programming.
- Embedded C and modular programming.
- ADC interfacing.
- Internal RTC configuration and programming.
- LCD and keypad interfacing.
- Interrupt handling.
- Embedded hardware integration and debugging.

---

<p align="center">
  <b>Designed and developed as an Embedded Systems Project.</b>
</p>
