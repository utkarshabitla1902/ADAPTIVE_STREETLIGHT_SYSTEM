// Header file for 4x4 matrix keypad functions

#include "types.h"

// Initialize keypad GPIO pins
void InitKPM(void);

// Check whether any keypad column detects a key press
u8   ColScan(void);

// Identify the row in which the key is pressed
u8   RowCheck(void);

// Identify the column in which the key is pressed
u8   ColCheck(void);

// Scan the keypad and return the pressed key
u8   KeyScan(void);

// Read a multi-digit number from the keypad
u32  ReadNum(void);

// Read a multi-digit number and return the last pressed key
void ReadNum2(u32 *,u8 *);