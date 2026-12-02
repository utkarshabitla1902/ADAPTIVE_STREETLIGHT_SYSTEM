# Hardware Documentation

This folder contains the hardware design, component details, circuit diagram and connection information of the **Adaptive Streetlight System**.

## Documentation

### 1. Component Details
[View Component Details](component_details.md)

Description and specifications of the hardware components used in the project.

### 2. Hardware Connections and Pin Configuration
[View Hardware Connections](hardware_connections.md)

Details of the LPC2148 peripheral connections and pin assignments used in the project.

### 3. Circuit Diagram

The following diagram illustrates the hardware arrangement and connections of the Adaptive Streetlight System.

![Adaptive Streetlight System Circuit Diagram](circuit_diagram.png)

## Hardware Overview

The system is developed using the **LPC2148 ARM7 development board** as the main controller.

The major hardware components include:

- LPC2148 ARM7 Development Board
- LDR Sensor Module
- 16 × 2 LCD Display
- 4 × 4 Matrix Keypad
- Buzzer
- RTC (Real-Time Clock)
- Streetlight output using the development board LED

## Working Principle

The LDR sensor detects the surrounding light intensity. The LPC2148 reads the sensor value through its internal ADC and controls the streetlight output according to the programmed threshold.

The internal RTC provides the current time for scheduled streetlight operation. The keypad allows the user to configure the ON time, OFF time and LDR threshold. The LCD displays the system status, time and sensor readings.

The buzzer provides audio feedback during user interaction.
The hardware is organized around the LPC2148 microcontroller, which interfaces with the input, display and output peripherals to perform automatic streetlight control.
