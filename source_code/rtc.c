#include <LPC21xx.h>
#include "rtc.h"

// Initialize the internal RTC of LPC2148
void RTC_Init(void)
{
    // LPC2148: Select external 32.768 kHz RTC clock
    // Enable RTC without resetting its counters
		CCR = RTC_RESET;
    CCR = RTC_ENABLE | RTC_CLKSRC;
}

// Set the current time in the RTC registers
void SetRTCTimeInfo(u32 hour, u32 min, u32 sec)
{
    HOUR = hour;    // Set hours
    MIN = min;      // Set minutes
    SEC = sec;      // Set seconds
}

// Read the current time from the RTC registers
// Pointer arguments are used to return multiple values
void GetRTCTimeInfo(u32 *hour, u32 *min, u32 *sec)
{
    *hour = HOUR;   // Read hours
    *min = MIN;     // Read minutes
    *sec = SEC;     // Read seconds
}

// Set the current date in the RTC registers
void SetRTCDateInfo(u32 date, u32 month, u32 year)
{
    DOM = date;     // Set day of month
    MONTH = month;  // Set month
    YEAR = year;    // Set year
}

// Read the date from the RTC registers
void GetRTCDateInfo(u32 *date, u32 *month, u32 *year)
{
    *date = DOM;    // Read day of month
    *month = MONTH; // Read month
    *year = YEAR;   // Read year
}

// Set the day of the week in the RTC
void SetRTCDay(u32 day)
{
    DOW = day;
}

// Read the current day of the week
void GetRTCDay(u32 *day)
{
    *day = DOW;
	  
}