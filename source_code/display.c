// Include LPC2148 register definitions.
#include <LPC21xx.h>

// Include user-defined data types.
#include "types.h"

// Include LCD functions.
#include "lcd.h"

// Include LCD command definitions.
#include "lcd_defines.h"

// Include RTC functions.
#include "rtc.h"

// Include delay functions.
#include "delay.h"

// Include display function declarations.
#include "display.h"

// Include menu variables such as ON time, OFF time and LDR threshold.
#include "menu.h"

// Include ADC functions.
#include "adc.h"

// Include ADC channel definitions.
#include "adc_defines.h"

// Define P0.0 as the streetlight control pin.
#define STREETLIGHT_PIN (1U << 0)


// Initialize the streetlight output pin.
void InitStreetLight(void)
{
    // Configure P0.0 as GPIO by clearing its pin function bits.
    PINSEL0 &= ~(3U << 0);

    // Configure P0.0 as an output pin.
    IODIR0 |= STREETLIGHT_PIN;

    // Keep the streetlight OFF during initialization.
    IOCLR0 = STREETLIGHT_PIN;
}


// Turn ON the streetlight.
void StreetLightON(void)
{
    // Set P0.0 HIGH to activate the streetlight.
    IOSET0 = STREETLIGHT_PIN;
}


// Turn OFF the streetlight.
void StreetLightOFF(void)
{
    // Clear P0.0 LOW to deactivate the streetlight.
    IOCLR0 = STREETLIGHT_PIN;
}


// Initialize a custom bulb symbol in LCD CGRAM.
void InitBulbCharacter(void)
{
    // Store the 8-row pixel pattern of the bulb character.
    u8 bulb[8] =
    {
        0x04,   // Row 1: Display the top of the bulb.
        0x0E,   // Row 2: Display the upper bulb shape.
        0x0E,   // Row 3: Display the bulb body.
        0x0E,   // Row 4: Continue the bulb body.
        0x0E,   // Row 5: Continue the bulb body.
        0x1F,   // Row 6: Display the bulb base.
        0x0E,   // Row 7: Display the lower connection.
        0x04    // Row 8: Complete the bulb symbol.
    };

    // Declare a counter for writing all 8 rows.
    u8 i;

    // Select CGRAM address for custom character number 0.
    CmdLCD(0x40);

    // Write all 8 rows of the custom character into CGRAM.
    for(i = 0; i < 8; i++)
        CharLCD(bulb[i]);

    // Return to DDRAM for normal LCD display operations.
    CmdLCD(0x80);
}


// Display a number using exactly two digits.
void Display2Digit(u32 num)
{
    // Extract and display the tens digit.
    CharLCD((num / 10) + '0');

    // Extract and display the units digit.
    CharLCD((num % 10) + '0');
}


// Display a number without unnecessary leading zeros.
void Display4Digit(u32 num)
{
    // Track whether a non-zero leading digit has been displayed.
    u8 started = 0;

    // Display the thousands digit only when the number is at least 1000.
    if(num >= 1000)
    {
        // Extract and display the thousands digit.
        CharLCD((num / 1000) + '0');

        // Indicate that number display has started.
        started = 1;
    }

    // Display the hundreds digit if needed.
    if(num >= 100 || started)
    {
        // Extract and display the hundreds digit.
        CharLCD(((num / 100) % 10) + '0');

        // Indicate that number display has started.
        started = 1;
    }

    // Display the tens digit if needed.
    if(num >= 10 || started)
    {
        // Extract and display the tens digit.
        CharLCD(((num / 10) % 10) + '0');

        // Indicate that number display has started.
        started = 1;
    }

    // Always display the units digit.
    CharLCD((num % 10) + '0');
}


// Read and display the current RTC time.
void DisplayTime(void)
{
    // Declare variables to store hour, minute and second.
    u32 hour, min, sec;

    // Read the current time from RTC registers.
    GetRTCTimeInfo(&hour, &min, &sec);

    // Move the LCD cursor to the beginning of the first line.
    CmdLCD(GOTO_LINE1_POS0);

    // Display the time label.
    StrLCD("TIME:");

    // Display the hour in two-digit format.
    Display2Digit(hour);

    // Display the separator between hour and minute.
    CharLCD(':');

    // Display the minute in two-digit format.
    Display2Digit(min);

    // Display the separator between minute and second.
    CharLCD(':');

    // Display the second in two-digit format.
    Display2Digit(sec);

    // Clear the remaining display positions with spaces.
    StrLCD("   ");
}


// Display the weekday name based on its numeric value.
void DisplayDay(u32 day)
{
    // Select the weekday corresponding to the RTC day value.
    switch(day)
    {
        // Display Sunday for day value 0.
        case SUN: StrLCD("SUN"); break;

        // Display Monday for day value 1.
        case MON: StrLCD("MON"); break;

        // Display Tuesday for day value 2.
        case TUE: StrLCD("TUE"); break;

        // Display Wednesday for day value 3.
        case WED: StrLCD("WED"); break;

        // Display Thursday for day value 4.
        case THU: StrLCD("THU"); break;

        // Display Friday for day value 5.
        case FRI: StrLCD("FRI"); break;

        // Display Saturday for day value 6.
        case SAT: StrLCD("SAT"); break;

        // Display dashes for an invalid day value.
        default:  StrLCD("---"); break;
    }
}


// Read and display the current RTC date and weekday.
void DisplayDate(void)
{
    // Declare variables to store date, month, year and weekday.
    u32 date, month, year, day;

    // Read the current date, month and year from RTC.
    GetRTCDateInfo(&date, &month, &year);

    // Read the current weekday from RTC.
    GetRTCDay(&day);

    // Move the LCD cursor to the beginning of the second line.
    CmdLCD(GOTO_LINE2_POS0);

    // Display the date.
    Display2Digit(date);

    // Display the date separator.
    CharLCD('/');

    // Display the month.
    Display2Digit(month);

    // Display the month-year separator.
    CharLCD('/');

    // Display the complete four-digit year.
    Display4Digit(year);

    // Add a space before displaying the weekday.
    CharLCD(' ');

    // Display the weekday name.
    DisplayDay(day);
}


// Display the welcome screen when the system starts.
void DisplayHomeScreen(void)
{
    // Clear any previously displayed LCD content.
    CmdLCD(CLEAR_LCD);

    // Move the cursor to the first line.
    CmdLCD(GOTO_LINE1_POS0);

    // Display the project name.
    StrLCD("ADAPTIVE LIGHT");

    // Move the cursor to the second line.
    CmdLCD(GOTO_LINE2_POS0);

    // Display the system label.
    StrLCD("SYSTEM");

    // Keep the welcome message visible for two seconds.
    delay_ms(2000);

    // Clear the LCD before normal operation begins.
    CmdLCD(CLEAR_LCD);
}


// Display the configured streetlight ON and OFF timings.
void DisplaySchedule(void)
{
    // Clear the LCD before displaying the schedule.
    CmdLCD(CLEAR_LCD);

    // Move the cursor to the first line.
    CmdLCD(GOTO_LINE1_POS0);

    // Display the ON time label.
    StrLCD("ON:");

    // Display the configured ON hour.
    Display2Digit(onHour);

    // Display the time separator.
    CharLCD(':');

    // Display the configured ON minute.
    Display2Digit(onMinute);

    // Display the time separator.
    CharLCD(':');

    // Display the configured ON second.
    Display2Digit(onSecond);

    // Move the cursor to the second line.
    CmdLCD(GOTO_LINE2_POS0);

    // Display the OFF time label.
    StrLCD("OFF:");

    // Display the configured OFF hour.
    Display2Digit(offHour);

    // Display the time separator.
    CharLCD(':');

    // Display the configured OFF minute.
    Display2Digit(offMinute);

    // Display the time separator.
    CharLCD(':');

    // Display the configured OFF second.
    Display2Digit(offSecond);
}


/*
 * Automatic streetlight control:
 * 1. Check whether the RTC schedule is active.
 * 2. Keep the lamp OFF outside the configured schedule.
 * 3. Inside the schedule, compare the ADC value with the LDR threshold.
 * 4. Turn ON the lamp when the ADC value reaches the threshold.
 * 5. Keep the lamp OFF if ADC reading fails.
 */
void AutomaticMode(void)
{
    // Store the 10-bit digital value received from the ADC.
    u16 adcValue = 0;

    // Store the corresponding analog voltage.
    f32 voltage = 0.0f;

    // Store the ADC conversion status.
    u8 adcStatus;

    // Store whether the current RTC time is within the schedule.
    u8 scheduleActive;

    // Track the actual streetlight state for LCD display.
    u8 isLightOn = 0;

    // Retain the LCD page number between function calls.
    static u8 displayPage = 0;

    // Check whether the current RTC time is within the ON schedule.
    scheduleActive = CheckSchedule();

    // Read the LDR voltage through ADC channel 1.
    adcStatus = Read_ADC(ADC_CHANNEL, &adcValue, &voltage);

    // First check the RTC schedule before controlling the lamp.
    if(!scheduleActive)
    {
        // Turn OFF the lamp outside the configured schedule.
        StreetLightOFF();

        // Update the displayed lamp status.
        isLightOn = 0;
    }

    // Check the LDR reading only when the schedule is active and ADC succeeds.
    else if(adcStatus == 1)
    {
        // Compare the ADC reading with the configured LDR threshold.
        if(adcValue >= ldrThreshold)
        {
            // Turn ON the streetlight when the threshold condition is met.
            StreetLightON();

            // Update the displayed lamp status.
            isLightOn = 1;
        }
        else
        {
            // Turn OFF the streetlight when the threshold condition is not met.
            StreetLightOFF();

            // Update the displayed lamp status.
            isLightOn = 0;
        }
    }
    else
    {
        // Turn OFF the lamp if ADC conversion fails.
        StreetLightOFF();

        // Update the displayed lamp status.
        isLightOn = 0;
    }

    // Select the time and date display page.
    if(displayPage == 0)
    {
        // Clear the previous LCD page.
        CmdLCD(CLEAR_LCD);

        // Display the current RTC time.
        DisplayTime();

        // Display the current RTC date and weekday.
        DisplayDate();
    }
    else
    {
        // Clear the previous LCD page.
        CmdLCD(CLEAR_LCD);

        // Move the cursor to the first line.
        CmdLCD(GOTO_LINE1_POS0);

        // Display the LDR reading label.
        StrLCD("LDR=");

        // Display the ADC value when conversion is successful.
        if(adcStatus == 1)
            Display4Digit(adcValue);

        // Display an error message if ADC conversion fails.
        else
            StrLCD("ERROR");

        // Move the cursor to the second line.
        CmdLCD(GOTO_LINE2_POS0);

        // Display the bulb status label.
        StrLCD("BULB:");

        // Display the custom bulb character stored in CGRAM slot 0.
        CharLCD(0);

        // Display ON when the streetlight is active.
        if(isLightOn)
            StrLCD(" ON");

        // Otherwise, display OFF.
        else
            StrLCD(" OFF");
    }

    // Keep the current LCD page visible for two seconds.
    delay_ms(2000);

    // Toggle between the time/date page and LDR/bulb page.
    displayPage = !displayPage;
}


// Check whether the current RTC time is within the configured schedule.
u8 CheckSchedule(void)
{
    // Declare variables to store the current RTC time.
    u32 hour, min, sec;

    // Store the current time as total seconds.
    u32 currentTime;

    // Store the configured ON and OFF times as total seconds.
    u32 onTime, offTime;

    // Read the current hour, minute and second from RTC.
    GetRTCTimeInfo(&hour, &min, &sec);

    // Convert the current time into seconds from midnight.
    currentTime = (hour * 3600U) + (min * 60U) + sec;

    // Convert the configured ON time into seconds.
    onTime = (onHour * 3600U) + (onMinute * 60U) + onSecond;

    // Convert the configured OFF time into seconds.
    offTime = (offHour * 3600U) + (offMinute * 60U) + offSecond;

    // Reject the schedule if ON and OFF times are identical.
    if(onTime == offTime)
        return 0;

    // Handle a schedule that starts and ends on the same day.
    // Example: ON at 06:00 and OFF at 18:00.
    if(onTime < offTime)
    {
        // Check whether the current time is within the ON/OFF interval.
        if(currentTime >= onTime && currentTime < offTime)
            return 1;

        // Return 0 when the current time is outside the interval.
        return 0;
    }

    // Handle an overnight schedule crossing midnight.
    // Example: ON at 18:00 and OFF at 06:00.
    if(currentTime >= onTime || currentTime < offTime)
        return 1;

    // Return 0 when the current time is outside the overnight schedule.
    return 0;
}