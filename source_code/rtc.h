#ifndef RTC_H
#define RTC_H

#include "types.h"

// Clock frequency configuration
#define FOSC 12000000          // External oscillator frequency: 12 MHz
#define CCLK (FOSC * 5)        // CPU clock frequency: 60 MHz
#define PCLK (CCLK / 4)        // Peripheral clock frequency: 15 MHz

// Prescaler values used for RTC clock calibration
#define PREINT_VAL  ((PCLK / 32768) - 1)
#define PREFRAC_VAL (PCLK - ((PREINT_VAL + 1) * 32768))

// RTC Control Register bit definitions
#define RTC_ENABLE  (1U << 0)  // Enable RTC
#define RTC_RESET   (1U << 1)  // Reset RTC counters
#define RTC_CLKSRC  (1U << 4)  // Select RTC clock source

// Day-of-week values used by the application
#define SUN 0
#define MON 1
#define TUE 2
#define WED 3
#define THU 4
#define FRI 5
#define SAT 6

// Initialize the RTC peripheral
void RTC_Init(void);

// Functions to set and read time
void SetRTCTimeInfo(u32 hour, u32 min, u32 sec);
void GetRTCTimeInfo(u32 *hour, u32 *min, u32 *sec);

// Functions to set and read date
void SetRTCDateInfo(u32 date, u32 month, u32 year);
void GetRTCDateInfo(u32 *date, u32 *month, u32 *year);

// Functions to set and read day of the week
void SetRTCDay(u32 day);
void GetRTCDay(u32 *day);

// Check whether the RTC time and date values are valid
u8 IsValidTimeDate(void);

#endif