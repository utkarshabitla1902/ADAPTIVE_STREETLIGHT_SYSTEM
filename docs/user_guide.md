# User Guide

## Adaptive Streetlight System Using LPC2148 ARM7

### 1. Introduction

This user guide explains how to operate and configure the Adaptive Streetlight System.

The system automatically controls the streetlight based on the configured time schedule and surrounding light intensity.

### 2. System Startup

1. Power ON the LPC2148 development board.
2. Wait for the controller to initialize its peripherals.
3. The LCD displays the system information.
4. The system enters its automatic operating mode.

### 3. Automatic Streetlight Operation

The system operates automatically using the RTC schedule and LDR sensor reading.

- During the configured operating schedule, the controller checks the ambient light intensity.
- When the ADC reading reaches or exceeds the configured LDR threshold, the streetlight turns ON.
- When the ADC reading is below the threshold, the streetlight turns OFF.
- Outside the configured schedule, the streetlight remains OFF.

### 4. Configuration Menu

The configuration menu can be requested using the external interrupt input EINT0.

The keypad is used to enter and configure the required values.

The available configuration options include:

- Streetlight ON time
- Streetlight OFF time
- LDR threshold
- RTC time
- RTC date
- RTC day

Follow the prompts displayed on the LCD to enter the required values.

How to enter a setting:
 -Enter the required digits using the numeric keys.
 -Press * to delete the last digit if you make a mistake.
 -After entering all required digits, the LCD displays the save/cancel          instructions.
 -Press # to save or C to cancel.

### 5. Display Information

The 16×2 LCD displays:

- Current time and date
- LDR ADC reading
- Streetlight status

The display alternates between the time/date information and sensor/status information.

### 6. Buzzer Indication

The buzzer provides audio feedback during user interaction with the system.

### 7. Important Notes

- Ensure that the development board receives a proper power supply.
- Check the LDR sensor connections before operating the system.
- Configure the RTC time and date correctly.
- Set a suitable LDR threshold according to the sensor readings.
- Ensure that the required peripherals are properly connected.

### 8. System Shutdown

Switch OFF the power supply to the LPC2148 development board when the system is no longer required.
