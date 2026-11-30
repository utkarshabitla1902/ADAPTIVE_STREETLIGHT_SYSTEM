// display.h
// Contains function declarations related to display and streetlight control.

#ifndef DISPLAY_H
#define DISPLAY_H

// Include user-defined data types.
#include "types.h"

// Initialize the streetlight output pin.
void InitStreetLight(void);

// Turn ON the streetlight.
void StreetLightON(void);

// Turn OFF the streetlight.
void StreetLightOFF(void);

// Display the configured ON and OFF schedule.
void DisplaySchedule(void);

// Display a two-digit number on the LCD.
void Display2Digit(u32 num);

// Display a four-digit number on the LCD.
void Display4Digit(u32 num);

// Display the current RTC time.
void DisplayTime(void);

// Display the current RTC date.
void DisplayDate(void);

// Display the current day of the week.
void DisplayDay(u32 day);

// Display the project welcome screen.
void DisplayHomeScreen(void);

// Create the custom bulb character in LCD memory.
void InitBulbCharacter(void);

// Execute automatic streetlight control.
void AutomaticMode(void);

// Check whether the current time is within the configured schedule.
u8 CheckSchedule(void);

#endif