# Hardware Connections and Pin Configuration

## 1. Microcontroller
LPC2148 ARM7 Development Board is the main controller.

## 2. LDR Sensor
| Signal | LPC2148 Pin |
|---|---|
| Analog Output | P0.28 / AD0.1 |

## 3. Streetlight
| Signal | LPC2148 Pin |
|---|---|
| Control Output | P0.0 |

## 4. LCD Display
16x2 LCD using 8-bit mode.

| LCD Signal | LPC2148 Pin |
|---|---|
| D0-D7 | P0.8-P0.15 |
| RS | P0.16 |
| RW | P0.17 |
| EN | P0.18 |

## 5. Keypad
4x4 Matrix Keypad.

| Keypad Signal | LPC2148 Pin |
|---|---|
| ROW0 | P1.16 |
| ROW1 | P1.17 |
| ROW2 | P1.18 |
| ROW3 | P1.19 |
| COL0 | P1.20 |
| COL1 | P1.21 |
| COL2 | P1.22 |
| COL3 | P1.23 |

## 6. Buzzer
| Signal | LPC2148 Pin |
|---|---|
| Control | P1.24 |

## 7. External Interrupt
| Signal | LPC2148 Pin |
|---|---|
| EINT0 Button | P0.1 |

## 8. Real-Time Clock
The LPC2148 internal RTC peripheral is used to maintain
the current time and date for scheduled streetlight control.

## Pin Connection Diagram

![LPC2148 Pin Connections](pin_connections.png)

