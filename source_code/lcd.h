// lcd.h
// Function declarations shared by the LCD driver and application files.
#include "types.h"             // Provides project data types such as u8, u32, s32 and f32.

void InitLCD(void);             // Configure the GPIO pins and initialize the LCD.

void CmdLCD(u8 cmd);             // Send an instruction/command to the LCD.

void CharLCD(u8 data);           // Display one character on the LCD.

void StrLCD(const char *p);      // Display a null-terminated string on the LCD.

void U32LCD(u32 num);            // Display an unsigned integer value.

void S32LCD(s32 num);            // Display a signed integer value, including its minus sign.

void F32LCD(f32 num, u8 nDP);    // Display a floating-point value with the requested decimal places.
