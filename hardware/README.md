# Hardware Documentation

This folder contains the hardware design, component details, circuit diagram and connection information of the **Adaptive Streetlight System using LPC2148 ARM7**.

## Documentation

### 1. Component Details
[Component Details](component_details.md)

Description of the hardware components used in the project, including the LPC2148 microcontroller, LDR sensor, LCD, keypad, RTC, buzzer and other peripherals.

### 2. Hardware Connections and Pin Configuration
[Hardware Connections and Pin Configuration](hardware_connections.md)

Details of the peripheral connections with the LPC2148 development board, including GPIO pin assignments and the pin connection diagram.

### 3. Circuit Diagram

The following circuit diagram illustrates the hardware arrangement and electrical connections of the Adaptive Streetlight System.

![Adaptive Streetlight System Circuit Diagram](circuit_diagram.png)

## Hardware Overview

The system is developed using the **LPC2148 ARM7 development board** as the main controller.

The hardware includes:

- LPC2148 ARM7 Development Board
- LDR Sensor for ambient light detection
- 16×2 LCD for displaying system information
- 4×4 Matrix Keypad for user input
- Internal RTC for time-based streetlight scheduling
- 32.768 kHz Crystal for RTC operation
- Buzzer for audio indication
- On-board LED for streetlight output

The LDR sensor provides ambient light information to the LPC2148 through its internal ADC. The RTC maintains the time for scheduled streetlight operation. Based on the programmed time and light intensity, the controller switches the on-board LED ON or OFF.

## Hardware Design

The hardware is organized around the LPC2148 microcontroller, which interfaces with the input, display and output peripherals to perform automatic streetlight control.
