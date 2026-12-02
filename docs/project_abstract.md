# Project Abstract

## Adaptive Streetlight System Using LPC2148 ARM7

### Abstract

The Adaptive Streetlight System is an embedded system-based project designed to automate streetlight operation based on ambient light intensity and predefined time schedules. The system uses the LPC2148 ARM7 microcontroller as its central processing unit to monitor environmental conditions and control the streetlight output.

An LDR (Light Dependent Resistor) sensor is used to detect the surrounding light intensity. The sensor output is interfaced with the internal 10-bit ADC of the LPC2148 through analog input channel AD0.1 (P0.28). Based on the ADC reading and a predefined threshold value, the controller determines whether the streetlight should be switched ON or OFF.

The system also uses the internal Real-Time Clock (RTC) of the LPC2148 to maintain time and operate the streetlight according to user-configurable ON and OFF schedules. A 16×2 LCD is used to display the current time, date, sensor readings and streetlight status. A 4×4 matrix keypad allows users to configure the operating schedule and LDR threshold. A buzzer provides audio feedback during user interaction.

The system integrates sensor-based automation with time-based scheduling to provide flexible streetlight control. It demonstrates the practical application of ARM7 microcontrollers, embedded C programming, ADC interfacing, RTC configuration and peripheral interfacing in an automation system.

### Keywords

LPC2148, ARM7, Embedded C, Adaptive Streetlight, LDR Sensor, ADC, RTC, LCD, Keypad, Automation.
