#ifndef KPM_DEFINES_H
#define KPM_DEFINES_H

// Keypad row pin positions on Port 1
#define ROW0 16
#define ROW1 17
#define ROW2 18
#define ROW3 19

// Keypad column pin positions on Port 1
#define COL0 20
#define COL1 21
#define COL2 22
#define COL3 23

// Mask for selecting all four keypad row pins
#define ROW_MASK (0x0F << ROW0)

// Mask for selecting all four keypad column pins
#define COL_MASK (0x0F << COL0)

#endif