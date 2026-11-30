// menu.h
// Contains declarations and shared variables for configuration operations.

#ifndef MENU_H
#define MENU_H

// Include user-defined data types.
#include "types.h"

// Open the main configuration menu.
void ConfigurationMenu(void);

// Configure the streetlight ON time.
void SetOnTime(void);

// Configure the streetlight OFF time.
void SetOffTime(void);

// Access the globally stored streetlight ON hour.
extern u8 onHour;

// Access the globally stored streetlight ON minute.
extern u8 onMinute;

// Access the globally stored streetlight ON second.
extern u8 onSecond;

// Access the globally stored streetlight OFF hour.
extern u8 offHour;

// Access the globally stored streetlight OFF minute.
extern u8 offMinute;

// Access the globally stored streetlight OFF second.
extern u8 offSecond;

// Access the globally stored LDR threshold.
extern u32 ldrThreshold;

#endif