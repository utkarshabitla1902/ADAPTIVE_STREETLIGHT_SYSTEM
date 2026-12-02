# Testing and Results

## Adaptive Streetlight System Using LPC2148 ARM7

### 1. Introduction

The Adaptive Streetlight System is tested to verify the operation of its individual peripherals and the overall automatic streetlight control.

The testing focuses on ADC operation, RTC scheduling, LDR-based control, LCD display, keypad input, external interrupt and buzzer operation.

### 2. Testing of Individual Modules

| Module | Testing Description |
|---|---|
| LCD | Verified display initialization and information display. |
| RTC | Checked time and date reading and schedule operation. |
| ADC | Verified analog-to-digital conversion of the LDR sensor input. |
| LDR | Checked sensor readings under different light conditions. |
| Keypad | Checked user input and configuration operations. |
| External Interrupt | Checked configuration menu request through EINT0. |
| Buzzer | Checked audio feedback during user interaction. |
| Streetlight Output | Checked ON/OFF control through P0.0. |

### 3. Functional Test Cases

| Test Case | Test Description | Expected Behaviour |
|---|---|---|
| TC01 | Power ON the system | Peripherals initialize and LCD displays system information. |
| TC02 | Current time outside the schedule | Streetlight remains OFF. |
| TC03 | Schedule active and ADC value reaches threshold | Streetlight turns ON. |
| TC04 | Schedule active and ADC value is below threshold | Streetlight remains OFF. |
| TC05 | ADC conversion failure | Streetlight turns OFF. |
| TC06 | Overnight schedule | System correctly handles the schedule across midnight. |
| TC07 | Configure ON/OFF timings | User can configure the operating schedule. |
| TC08 | Configure LDR threshold | User can change the threshold value. |
| TC09 | Request configuration menu through EINT0 | Configuration menu is requested. |
| TC10 | LCD status display | Time, date, ADC reading and bulb status are displayed. |

### 4. Observations

The following observations should be recorded during practical testing:

- ADC readings under different lighting conditions.
- Streetlight response to changes in LDR readings.
- Correctness of RTC-based scheduling.
- Operation of the configuration menu.
- Correct display of system information on the LCD.

### 5. Results

The test cases listed above define the expected behaviour of the Adaptive Streetlight System.

Actual test observations and photographs should be added after verification on the hardware setup.

### 6. Conclusion

The testing process verifies the integration of the LPC2148 microcontroller with its ADC, RTC, LCD, keypad, buzzer and streetlight output.

The system combines time-based scheduling with LDR-based light detection to achieve automatic streetlight control.
