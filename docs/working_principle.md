# Working Principle

## Adaptive Streetlight System Using LPC2148 ARM7

### 1. Introduction

The Adaptive Streetlight System operates using two main conditions: ambient light intensity and predefined time schedules. The LPC2148 ARM7 microcontroller processes the sensor readings and RTC information to control the streetlight output.

### 2. System Initialization

When the system is powered ON, the LPC2148 initializes the required peripherals, including the LCD, keypad, ADC, RTC, buzzer and external interrupt.

The LCD displays the system information, and the controller enters the main operating mode.

### 3. LDR Sensor and ADC Operation

The LDR sensor detects the surrounding light intensity and provides an analog output.

- The LDR module analog output is connected to P0.28 (AD0.1).
- The internal 10-bit ADC of the LPC2148 converts the analog signal into a digital value.
- The ADC provides a reading in the range of 0 to 1023.
- The controller compares the ADC reading with the configured LDR threshold.

When the ADC reading is greater than or equal to the threshold, the streetlight is switched ON. Otherwise, it is switched OFF.

### 4. RTC-Based Time Scheduling

The internal Real-Time Clock (RTC) of the LPC2148 maintains the current time and date.

The user can configure the streetlight ON and OFF timings using the keypad.

The controller checks the current RTC time against the configured schedule. The system supports both normal and overnight schedules.

For example, a schedule from 6:00 PM to 6:00 AM remains active across midnight.

### 5. Streetlight Control

The streetlight output is controlled through P0.0 of the LPC2148 development board.

The controller checks the RTC schedule first.

- If the current time is outside the configured schedule, the streetlight is switched OFF.
- If the schedule is active, the controller reads the LDR value.
- If the ADC reading is greater than or equal to the configured threshold, the streetlight is switched ON.
- If the ADC reading is below the threshold, the streetlight is switched OFF.
- If ADC conversion fails, the streetlight is switched OFF.

### 6. LCD Display Operation

A 16×2 LCD is used to display system information, including:

- Current time and date
- LDR ADC reading
- Streetlight ON/OFF status
- Configured operating information

The display alternates between time/date information and LDR/bulb status.

### 7. Keypad Operation

A 4×4 matrix keypad is used for user interaction and configuration.

It allows the user to configure:

- Streetlight ON time
- Streetlight OFF time
- LDR threshold
- RTC time
- RTC date
- RTC day

### 8. External Interrupt and Buzzer

The external interrupt EINT0 is connected through P0.1. It is used to request access to the configuration menu.

The buzzer connected to P1.24 provides audio feedback during user interaction.

### 9. Overall Operation

The system continuously checks the RTC schedule and ambient light conditions. Based on these inputs, the LPC2148 controls the streetlight output automatically.

This combination of time-based scheduling and light-dependent control provides adaptive streetlight operation.
