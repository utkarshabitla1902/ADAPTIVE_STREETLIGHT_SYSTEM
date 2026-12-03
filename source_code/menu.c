#include <LPC21xx.h>

#include "types.h"
#include "lcd.h"
#include "lcd_defines.h"
#include "delay.h"
#include "kpm.h"
#include "menu.h"
#include "buzzer.h"
#include "display.h"
#include "rtc.h"

// Default streetlight ON time used when the system starts.
u8 onHour = 18; // Declare the variable or function-related item used by this routine.
u8 onMinute = 0; // Declare the variable or function-related item used by this routine.
u8 onSecond = 0; // Declare the variable or function-related item used by this routine.

// Default streetlight OFF time used when the system starts.
u8 offHour = 6; // Declare the variable or function-related item used by this routine.
u8 offMinute = 0; // Declare the variable or function-related item used by this routine.
u8 offSecond = 0; // Declare the variable or function-related item used by this routine.

// Default ADC threshold used to decide the darkness level.
u32 ldrThreshold = 700; // Declare the variable or function-related item used by this routine.

// Wait for the pressed keypad key to be released.
// Small delays help avoid detecting the same press repeatedly.
static void WaitKeyRelease(void)
{
    delay_ms(30); // Provide the required delay before continuing.

    while(ColScan() == 0); // Store or update the value required by the current operation.

    delay_ms(30); // Provide the required delay before continuing.
}

// Display the keys used to confirm or cancel a setting.
static void DisplaySaveCancel(void)
{
    CmdLCD(CLEAR_LCD); // Send this command to control the LCD display position or state.

    CmdLCD(GOTO_LINE1_POS0); // Send this command to control the LCD display position or state.
    StrLCD("# TO SAVE"); // Display the specified text on the LCD.

    CmdLCD(GOTO_LINE2_POS0); // Send this command to control the LCD display position or state.
    StrLCD("C TO CANCEL"); // Display the specified text on the LCD.
}

// Display entered digits and placeholders for digits not entered yet.
// Separators are inserted for time (HH:MM:SS) and date (DD/MM/YYYY).
static void DisplayEnteredDigits(u8 *digits,
                                 u8 count,
                                 u8 totalDigits)
{
    u8 i; // Declare the variable or function-related item used by this routine.

    CmdLCD(GOTO_LINE2_POS0); // Send this command to control the LCD display position or state.

    for(i = 0; i < totalDigits; i++)
    {
        if(i < count)
            CharLCD(digits[i]); // Display this character on the LCD.
        else
            CharLCD('_'); // Display this character on the LCD.

        // HH:MM:SS
        if(totalDigits == 6 && (i == 1 || i == 3))
            CharLCD(':'); // Display this character on the LCD.

        // DD/MM/YYYY
        if(totalDigits == 8 && (i == 1 || i == 3))
            CharLCD('/'); // Display this character on the LCD.
    }
}

// Read a fixed number of numeric digits from the keypad.
// '*' removes the previous digit and 'C' cancels the operation.
static u8 ReadDigits(u8 *digits,
                     u8 totalDigits,
                     const char *title)
{
    u8 count = 0; // Declare the variable or function-related item used by this routine.
    u8 key; // Declare the variable or function-related item used by this routine.

    CmdLCD(CLEAR_LCD); // Send this command to control the LCD display position or state.

    CmdLCD(GOTO_LINE1_POS0); // Send this command to control the LCD display position or state.
    StrLCD(title); // Display the specified text on the LCD.

    DisplayEnteredDigits(digits, count, totalDigits); // Update the LCD with the required information.

    while(count < totalDigits)
    {
        key = KeyScan(); // Store or update the value required by the current operation.

        WaitKeyRelease(); // Wait for the keypad key to be released before the next scan.

        // Backspace
        if(key == '*')
        {
            if(count > 0)
            {
                count--; // Execute this operation as part of the current routine.

                DisplayEnteredDigits(digits,
                                     count,
                                     totalDigits); // Execute this operation as part of the current routine.
            }
            else
            {
                BuzzerBeep(); // Provide an audible indication to the user.
            }
        }

        // Cancel
        else if(key == 'C')
        {
            return 0; // Return the result to the calling function.
        }

        // Numeric input
        else if(key >= '0' && key <= '9')
        {
            digits[count] = key; // Store or update the value required by the current operation.
            count++; // Execute this operation as part of the current routine.

            DisplayEnteredDigits(digits,
                                 count,
                                 totalDigits); // Execute this operation as part of the current routine.
        }
        else
        {
            BuzzerBeep(); // Provide an audible indication to the user.
        }
    }

    // Ask the user to confirm the completed input before accepting it.
    DisplaySaveCancel(); // Update the LCD with the required information.

    while(1)
    {
        key = KeyScan(); // Store or update the value required by the current operation.

        WaitKeyRelease(); // Wait for the keypad key to be released before the next scan.

        if(key == '#')
            return 1; // Return the result to the calling function.

        else if(key == 'C')
            return 0; // Return the result to the calling function.

        else
            BuzzerBeep(); // Provide an audible indication to the user.
    }
}

// Convert ASCII numeric characters into their corresponding integer value.
static u32 ConvertDigits(u8 *digits, u8 count)
{
    u32 value = 0; // Declare the variable or function-related item used by this routine.
    u8 i; // Declare the variable or function-related item used by this routine.

    for(i = 0; i < count; i++)
    {
        value = value * 10 + (digits[i] - '0'); // Store or update the value required by the current operation.
    }

    return value; // Return the result to the calling function.
}
// Function to read two digits for an RTC field.
// The next field is displayed only after the user presses a confirmation key.
static u8 ReadTwoDigits(u8 *digits, const char *title)
{
    // Variable to count the number of digits entered by the user.
    u8 count = 0;

    // Variable to store the key pressed on the keypad.
    u8 key;

    // Loop counter used to display the entered digits.
    u8 i;

    // Repeat until the user completes the field or cancels the operation.
    while(1)
    {
        // Clear the LCD before displaying the current field.
        CmdLCD(CLEAR_LCD);

        // Move the LCD cursor to the first line, first position.
        CmdLCD(GOTO_LINE1_POS0);

        // Display the title of the current RTC field.
        StrLCD(title);

        // Move the LCD cursor to the second line, first position.
        CmdLCD(GOTO_LINE2_POS0);

        // Display two positions for the two-digit input.
        for(i = 0; i < 2; i++)
        {
            // Check whether a digit has been entered at this position.
            if(i < count)
            {
                // Display the digit already entered by the user.
                CharLCD(digits[i]);
            }
            else
            {
                // Display an underscore for an empty position.
                CharLCD('_');
            }
        }

        // Wait for the user to press a key on the keypad.
        key = KeyScan();

        // Wait until the pressed key is released.
        WaitKeyRelease();

        // Check whether the backspace key (*) was pressed.
        if(key == '*')
        {
            // Check whether at least one digit has been entered.
            if(count > 0)
            {
                // Remove the previously entered digit.
                count--;
            }
            else
            {
                // Generate a buzzer sound if there is no digit to delete.
                BuzzerBeep();
            }
        }

        // Check whether the cancel key (C) was pressed.
        else if(key == 'C')
        {
            // Return 0 to indicate that the user cancelled the operation.
            return 0;
        }

        // Check whether the pressed key is a numeric digit (0 to 9).
        else if(key >= '0' && key <= '9')
        {
            // Accept the digit only if fewer than two digits are entered.
            if(count < 2)
            {
                // Store the entered digit in the current position.
                digits[count] = key;

                // Increase the digit count after storing the digit.
                count++;
            }
            else
            {
                // Generate a buzzer sound if both digit positions are full.
                BuzzerBeep();
            }
        }

        // Check whether both digits have been entered.
        // Any non-numeric key other than * or C confirms the field.
        else if(count == 2)
        {
            // Return 1 to indicate that the current field is completed.
            return 1;
        }

        // Handle invalid keys or confirmation attempts before entering two digits.
        else
        {
            // Generate a buzzer sound to indicate an invalid operation.
            BuzzerBeep();
        }
    }
}

// Read six time digits and display them in HH:MM:SS format.
static u8 ReadTimeDigits(u8 *digits, const char *title)
{
    u8 count = 0; // Declare the variable or function-related item used by this routine.
    u8 key; // Declare the variable or function-related item used by this routine.
    u8 i; // Declare the variable or function-related item used by this routine.
    u8 digitIndex; // Declare the variable or function-related item used by this routine.

    while(1)
    {
        CmdLCD(CLEAR_LCD); // Send this command to control the LCD display position or state.
        CmdLCD(GOTO_LINE1_POS0); // Send this command to control the LCD display position or state.
        StrLCD(title); // Display the specified text on the LCD.

        CmdLCD(GOTO_LINE2_POS0); // Send this command to control the LCD display position or state.

        for(i = 0; i < 8; i++)
        {
            if(i == 2 || i == 5)
            {
                CharLCD(':'); // Display this character on the LCD.
            }
            else
            {
                if(i < 2)
                    digitIndex = i; // Store or update the value required by the current operation.
                else if(i < 5)
                    digitIndex = i - 1; // Store or update the value required by the current operation.
                else
                    digitIndex = i - 2; // Store or update the value required by the current operation.

                if(digitIndex < count)
                    CharLCD(digits[digitIndex]); // Display this character on the LCD.
                else
                    CharLCD('_'); // Display this character on the LCD.
            }
        }

        if(count == 6)
            return 1; // Return the result to the calling function.

        key = KeyScan(); // Store or update the value required by the current operation.
        WaitKeyRelease(); // Wait for the keypad key to be released before the next scan.

        if(key == '*')
        {
            if(count > 0)
                count--; // Execute this operation as part of the current routine.
            else
                BuzzerBeep(); // Provide an audible indication to the user.
        }
        else if(key == 'C')
        {
            return 0; // Return the result to the calling function.
        }
        else if(key >= '0' && key <= '9')
        {
            digits[count] = key; // Store or update the value required by the current operation.
            count++; // Execute this operation as part of the current routine.
        }
        else
        {
            BuzzerBeep(); // Provide an audible indication to the user.
        }
    }
}

// Display a confirmation message and provide two beeps after saving.
static void ShowSavedMessage(const char *message)
{
    CmdLCD(CLEAR_LCD); // Send this command to control the LCD display position or state.

    CmdLCD(GOTO_LINE1_POS0); // Send this command to control the LCD display position or state.
    StrLCD(message); // Display the specified text on the LCD.

    BuzzerDoubleBeep(); // Provide an audible indication to the user.

    delay_ms(1500); // Provide the required delay before continuing.
}

// Inform the user that the current setting operation was cancelled.
static void ShowCancelledMessage(void)
{
    CmdLCD(CLEAR_LCD); // Send this command to control the LCD display position or state.

    CmdLCD(GOTO_LINE1_POS0); // Send this command to control the LCD display position or state.
    StrLCD("SETTING CANCEL"); // Display the specified text on the LCD.

    BuzzerBeep(); // Provide an audible indication to the user.

    delay_ms(1200); // Provide the required delay before continuing.
}

// Inform the user when an entered time value is outside its valid range.
static void ShowInvalidTime(void)
{
    CmdLCD(CLEAR_LCD); // Send this command to control the LCD display position or state.

    CmdLCD(GOTO_LINE1_POS0); // Send this command to control the LCD display position or state.
    StrLCD("INVALID TIME"); // Display the specified text on the LCD.

    BuzzerBeep(); // Provide an audible indication to the user.

    delay_ms(1200); // Provide the required delay before continuing.
}

// Read, validate and save the streetlight ON time.
void SetOnTime(void)
{
    u8 digits[6]; // Declare the variable or function-related item used by this routine.
    u32 hour, minute, second; // Declare the variable or function-related item used by this routine.

    if(ReadTimeDigits(digits, "SET ON TIME"))
    {
        // Convert the six entered digits into hour, minute and second.
        hour = ConvertDigits(digits, 2); // Store or update the value required by the current operation.
        minute = ConvertDigits(&digits[2], 2); // Store or update the value required by the current operation.
        second = ConvertDigits(&digits[4], 2); // Store or update the value required by the current operation.

        // Validate the 24-hour time ranges before updating the settings.
        if(hour > 23 || minute > 59 || second > 59)
        {
            ShowInvalidTime(); // Display the corresponding status message to the user.
            return; // Return the result to the calling function.
        }

        // Store the validated ON time in the global schedule variables.
        onHour = hour; // Store or update the value required by the current operation.
        onMinute = minute; // Store or update the value required by the current operation.
        onSecond = second; // Store or update the value required by the current operation.

        ShowSavedMessage("ON TIME SAVED"); // Display the corresponding status message to the user.
    }
    else
    {
        ShowCancelledMessage(); // Display the corresponding status message to the user.
    }
}

// Read, validate and save the streetlight OFF time.
void SetOffTime(void)
{
    u8 digits[6]; // Declare the variable or function-related item used by this routine.
    u32 hour, minute, second; // Declare the variable or function-related item used by this routine.

    if(ReadTimeDigits(digits, "SET OFF TIME"))
    {
        // Convert the six entered digits into hour, minute and second.
        hour = ConvertDigits(digits, 2); // Store or update the value required by the current operation.
        minute = ConvertDigits(&digits[2], 2); // Store or update the value required by the current operation.
        second = ConvertDigits(&digits[4], 2); // Store or update the value required by the current operation.

        // Validate the 24-hour time ranges before updating the settings.
        if(hour > 23 || minute > 59 || second > 59)
        {
            ShowInvalidTime(); // Display the corresponding status message to the user.
            return; // Return the result to the calling function.
        }

        // Store the validated OFF time in the global schedule variables.
        offHour = hour; // Store or update the value required by the current operation.
        offMinute = minute; // Store or update the value required by the current operation.
        offSecond = second; // Store or update the value required by the current operation.

        ShowSavedMessage("OFF TIME SAVED"); // Display the corresponding status message to the user.
    }
    else
    {
        ShowCancelledMessage(); // Display the corresponding status message to the user.
    }
}

// Read and save the ADC threshold used by AutomaticMode() for LDR comparison.
static void SetLDRThreshold(void)
{
    u8 digits[4]; // Declare the variable or function-related item used by this routine.

    u32 value; // Declare the variable or function-related item used by this routine.

    if(ReadDigits(digits, 4, "LDR THRESHOLD"))
    {
        value = ConvertDigits(digits, 4); // Store or update the value required by the current operation.

        // A 10-bit ADC value must remain within the range 0 to 1023.
        if(value > 1023)
        {
            CmdLCD(CLEAR_LCD); // Send this command to control the LCD display position or state.

            StrLCD("INVALID VALUE"); // Display the specified text on the LCD.

            BuzzerBeep(); // Provide an audible indication to the user.

            delay_ms(1200); // Provide the required delay before continuing.

            return; // Return the result to the calling function.
        }

        // Store the validated threshold for automatic light control.
        ldrThreshold = value; // Store or update the value required by the current operation.

        ShowSavedMessage("THRESHOLD SAVED"); // Display the corresponding status message to the user.
    }
    else
    {
        ShowCancelledMessage(); // Display the corresponding status message to the user.
    }
}

// Configure the LPC2148 internal RTC time.
// The user enters hour, minute and second, then can edit hour/minute before saving.
void ConfigureRTCTime(void)
{
    u8 digits[2]; // Declare the variable or function-related item used by this routine.
    u8 key; // Declare the variable or function-related item used by this routine.
    u32 hour, minute, second; // Declare the variable or function-related item used by this routine.

    /* Enter Hour */
    if(!ReadTwoDigits(digits, "ENTER HOUR"))
    {
        ShowCancelledMessage(); // Display the corresponding status message to the user.
        return; // Return the result to the calling function.
    }

    hour = ConvertDigits(digits, 2); // Store or update the value required by the current operation.

    // Validate hour in 24-hour format.
    if(hour > 23)
    {
        ShowInvalidTime(); // Display the corresponding status message to the user.
        return; // Return the result to the calling function.
    }

    /* Enter Minute */
    if(!ReadTwoDigits(digits, "ENTER MIN"))
    {
        ShowCancelledMessage(); // Display the corresponding status message to the user.
        return; // Return the result to the calling function.
    }

    minute = ConvertDigits(digits, 2); // Store or update the value required by the current operation.

    // Minutes must be between 0 and 59.
    if(minute > 59)
    {
        ShowInvalidTime(); // Display the corresponding status message to the user.
        return; // Return the result to the calling function.
    }

    /* Enter Second */
    if(!ReadTwoDigits(digits, "ENTER SEC"))
    {
        ShowCancelledMessage(); // Display the corresponding status message to the user.
        return; // Return the result to the calling function.
    }

    second = ConvertDigits(digits, 2); // Store or update the value required by the current operation.

    // Seconds must be between 0 and 59.
    if(second > 59)
    {
        ShowInvalidTime(); // Display the corresponding status message to the user.
        return; // Return the result to the calling function.
    }

    /* Edit Menu */
    // Allow the user to edit hour or minute, or continue to the save prompt.
    while(1)
    {
        CmdLCD(CLEAR_LCD); // Send this command to control the LCD display position or state.
        CmdLCD(GOTO_LINE1_POS0); // Send this command to control the LCD display position or state.
        StrLCD("1.EDIT HOUR"); // Display the specified text on the LCD.

        CmdLCD(GOTO_LINE2_POS0); // Send this command to control the LCD display position or state.
        StrLCD("2.MIN 3.CONT"); // Display the specified text on the LCD.

        key = KeyScan(); // Store or update the value required by the current operation.
        WaitKeyRelease(); // Wait for the keypad key to be released before the next scan.

        if(key == '1')
        {
            if(!ReadTwoDigits(digits, "EDIT HOUR"))
            {
                ShowCancelledMessage(); // Display the corresponding status message to the user.
                return; // Return the result to the calling function.
            }

            hour = ConvertDigits(digits, 2); // Store or update the value required by the current operation.

            if(hour > 23)
            {
                ShowInvalidTime(); // Display the corresponding status message to the user.
            }
        }
        else if(key == '2')
        {
            if(!ReadTwoDigits(digits, "EDIT MIN"))
            {
                ShowCancelledMessage(); // Display the corresponding status message to the user.
                return; // Return the result to the calling function.
            }

            minute = ConvertDigits(digits, 2); // Store or update the value required by the current operation.

            if(minute > 59)
            {
                ShowInvalidTime(); // Display the corresponding status message to the user.
            }
        }
        else if(key == '3')
        {
            break; // Exit the current loop or switch branch.
        }
        else if(key == 'C')
        {
            ShowCancelledMessage(); // Display the corresponding status message to the user.
            return; // Return the result to the calling function.
        }
        else
        {
            BuzzerBeep(); // Provide an audible indication to the user.
        }
    }

    /* Final Save / Cancel */
    // Commit the entered RTC time only after the user confirms with '#'.
    DisplaySaveCancel(); // Update the LCD with the required information.

    while(1)
    {
        key = KeyScan(); // Store or update the value required by the current operation.
        WaitKeyRelease(); // Wait for the keypad key to be released before the next scan.

        if(key == '#')
        {
            SetRTCTimeInfo(hour, minute, second); // Write the validated setting to the RTC.
            ShowSavedMessage("RTC TIME SAVED"); // Display the corresponding status message to the user.
            return; // Return the result to the calling function.
        }
        else if(key == 'C')
        {
            ShowCancelledMessage(); // Display the corresponding status message to the user.
            return; // Return the result to the calling function.
        }
        else
        {
            BuzzerBeep(); // Provide an audible indication to the user.
        }
    }
}


// Read, validate and configure the RTC date in DD/MM/YYYY format.
static void ConfigureRTCDate(void)
{
    u8 digits[8]; // Declare the variable or function-related item used by this routine.

    u32 date, month, year; // Declare the variable or function-related item used by this routine.

    u32 maxDays; // Declare the variable or function-related item used by this routine.


    // Format: DD/MM/YYYY
    if(ReadDigits(digits, 8, "ENTER DATE"))
    {
        // Convert the entered digit groups into date, month and year.
        date = ConvertDigits(digits, 2); // Store or update the value required by the current operation.

        month = ConvertDigits(&digits[2], 2); // Store or update the value required by the current operation.

        year = ConvertDigits(&digits[4], 4); // Store or update the value required by the current operation.


        // Check the month range and minimum supported year.
        if(month < 1 || month > 12 || year < 2000)
        {
            CmdLCD(CLEAR_LCD); // Send this command to control the LCD display position or state.

            StrLCD("INVALID DATE"); // Display the specified text on the LCD.

            BuzzerBeep(); // Provide an audible indication to the user.

            delay_ms(1200); // Provide the required delay before continuing.

            return; // Return the result to the calling function.
        }


        // Determine the maximum valid number of days in the selected month.
        if(month == 2)
        {
            maxDays = 28; // Store or update the value required by the current operation.

            // Leap year check: divisible by 400, or divisible by 4 but not 100.
            if((year % 400 == 0) ||
               ((year % 4 == 0) && (year % 100 != 0)))
            {
                maxDays = 29; // Store or update the value required by the current operation.
            }
        }
        else if(month == 4 || month == 6 ||
                month == 9 || month == 11)
        {
            maxDays = 30; // Store or update the value required by the current operation.
        }
        else
        {
            maxDays = 31; // Store or update the value required by the current operation.
        }


        // Reject a day value that does not exist in the selected month.
        if(date < 1 || date > maxDays)
        {
            CmdLCD(CLEAR_LCD); // Send this command to control the LCD display position or state.

            StrLCD("INVALID DATE"); // Display the specified text on the LCD.

            BuzzerBeep(); // Provide an audible indication to the user.

            delay_ms(1200); // Provide the required delay before continuing.

            return; // Return the result to the calling function.
        }


        // Save the validated date in the RTC registers.
        SetRTCDateInfo(date, month, year); // Write the validated setting to the RTC.

        ShowSavedMessage("RTC DATE SAVED"); // Display the corresponding status message to the user.
    }
    else
    {
        ShowCancelledMessage(); // Display the corresponding status message to the user.
    }
}


// Read and configure the RTC day-of-week value (0 to 6).
static void ConfigureRTCDay(void)
{
    u8 digits[1]; // Declare the variable or function-related item used by this routine.

    u32 day; // Declare the variable or function-related item used by this routine.

    if(ReadDigits(digits, 1, "DAY 0-6"))
    {
        day = ConvertDigits(digits, 1); // Store or update the value required by the current operation.

        // Accept only the defined day values from SUN (0) to SAT (6).
        if(day > 6)
        {
            CmdLCD(CLEAR_LCD); // Send this command to control the LCD display position or state.

            StrLCD("INVALID DAY"); // Display the specified text on the LCD.

            BuzzerBeep(); // Provide an audible indication to the user.

            delay_ms(1200); // Provide the required delay before continuing.

            return; // Return the result to the calling function.
        }

        // Store the selected weekday in the RTC day-of-week register.
        SetRTCDay(day); // Write the validated setting to the RTC.

        ShowSavedMessage("RTC DAY SAVED"); // Display the corresponding status message to the user.
    }
    else
    {
        ShowCancelledMessage(); // Display the corresponding status message to the user.
    }
}


// Display and handle the RTC submenu for time, date and day configuration.
static void ConfigureRTC(void)
{
    u8 key; // Declare the variable or function-related item used by this routine.

    while(1)
    {
        CmdLCD(CLEAR_LCD); // Send this command to control the LCD display position or state.

        CmdLCD(GOTO_LINE1_POS0); // Send this command to control the LCD display position or state.
        StrLCD("A:TIME B:DATE"); // Display the specified text on the LCD.

        CmdLCD(GOTO_LINE2_POS0); // Send this command to control the LCD display position or state.
        StrLCD("C:DAY D:BACK"); // Display the specified text on the LCD.

        key = KeyScan(); // Store or update the value required by the current operation.

        WaitKeyRelease(); // Wait for the keypad key to be released before the next scan.

        // Route the selected key to the corresponding RTC setting function.
        switch(key)
        {
            case 'A':
                ConfigureRTCTime(); // Execute this operation as part of the current routine.
                break; // Exit the current loop or switch branch.

            case 'B':
                ConfigureRTCDate(); // Execute this operation as part of the current routine.
                break; // Exit the current loop or switch branch.

            case 'C':
                ConfigureRTCDay(); // Execute this operation as part of the current routine.
                break; // Exit the current loop or switch branch.

            case 'D':
                return; // Return the result to the calling function.

            default:
                BuzzerBeep(); // Provide an audible indication to the user.
                break; // Exit the current loop or switch branch.
        }
    }
}


// Display the main configuration menu options on the LCD.
static void DisplayMenuOptions(void)
{
    CmdLCD(CLEAR_LCD); // Send this command to control the LCD display position or state.

    CmdLCD(GOTO_LINE1_POS0); // Send this command to control the LCD display position or state.
    StrLCD("A:ON  B:OFF"); // Display the specified text on the LCD.

    CmdLCD(GOTO_LINE2_POS0); // Send this command to control the LCD display position or state.
    StrLCD("C:LDR  D:RTC"); // Display the specified text on the LCD.
}


// Main configuration menu used to change schedule, LDR threshold and RTC settings.
void ConfigurationMenu(void)
{
    u8 key; // Declare the variable or function-related item used by this routine.

    // Inform the user that configuration mode has been entered.
    CmdLCD(CLEAR_LCD); // Send this command to control the LCD display position or state.

    CmdLCD(GOTO_LINE1_POS0); // Send this command to control the LCD display position or state.
    StrLCD("CONFIGURATION"); // Display the specified text on the LCD.

    CmdLCD(GOTO_LINE2_POS0); // Send this command to control the LCD display position or state.
    StrLCD("MENU OPEN"); // Display the specified text on the LCD.

    delay_ms(1200); // Provide the required delay before continuing.

    while(1)
    {
        DisplayMenuOptions(); // Update the LCD with the required information.

        key = KeyScan(); // Store or update the value required by the current operation.

        WaitKeyRelease(); // Wait for the keypad key to be released before the next scan.

        // Execute the selected configuration operation.
        switch(key)
        {
            case 'A':
                SetOnTime(); // Execute this operation as part of the current routine.
                break; // Exit the current loop or switch branch.

            case 'B':
                SetOffTime(); // Execute this operation as part of the current routine.
                break; // Exit the current loop or switch branch.

            case 'C':
                SetLDRThreshold(); // Execute this operation as part of the current routine.
                break; // Exit the current loop or switch branch.

            case 'D':
                ConfigureRTC(); // Execute this operation as part of the current routine.
                break; // Exit the current loop or switch branch.

            case '*':
                CmdLCD(CLEAR_LCD); // Send this command to control the LCD display position or state.

                StrLCD("EXITING MENU"); // Display the specified text on the LCD.

                delay_ms(1000); // Provide the required delay before continuing.

                return; // Return the result to the calling function.

            default:
                BuzzerBeep(); // Provide an audible indication to the user.
                break; // Exit the current loop or switch branch.
        }
    }
}
