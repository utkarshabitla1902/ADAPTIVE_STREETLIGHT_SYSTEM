// main.c
// Main program of the Adaptive Streetlight System.

#include <LPC21xx.h>       // Include LPC2148 register definitions.

#include "types.h"         // Include user-defined data types.
#include "lcd.h"           // Include LCD functions.
#include "lcd_defines.h"   // Include LCD command definitions.
#include "delay.h"         // Include software delay functions.
#include "kpm.h"           // Include keypad functions.
#include "rtc.h"           // Include internal RTC functions.
#include "buzzer.h"        // Include buzzer functions.
#include "display.h"       // Include display and streetlight functions.
#include "menu.h"          // Include configuration menu functions.
#include "interrupt.h"     // Include external interrupt functions.
#include "adc.h"           // Include ADC functions.

int main(void)
{
    // Initialize the LCD for displaying system information.
    InitLCD();

    // Create the custom bulb symbol for the LCD.
    InitBulbCharacter();

    // Initialize the keypad for user input.
    InitKPM();

    // Initialize the internal RTC for timekeeping.
    RTC_Init();

    // Initialize the buzzer for audio feedback.
    InitBuzzer();

    // Configure the streetlight output pin.
    InitStreetLight();

    // Initialize ADC for reading LDR sensor values.
    Init_ADC();

    // Initialize external interrupt for menu activation.
    InitEINT0();

    // Display the project welcome screen.
    DisplayHomeScreen();

    // Continuously execute the streetlight control system.
    while(1)
    {
        // Check whether an external interrupt requested the menu.
        if(menuRequest == 1)
        {
            // Clear the request flag before opening the menu.
            menuRequest = 0;

            // Allow the user to configure system settings.
            ConfigurationMenu();

            // Clear the request flag after returning from the menu.
            menuRequest = 0;

            // Display the configured streetlight schedule.
            DisplaySchedule();

            // Keep the schedule visible for two seconds.
            delay_ms(2000);

            // Clear the LCD before automatic operation resumes.
            CmdLCD(CLEAR_LCD);
        }

        // Continuously control the streetlight using RTC and LDR conditions.
        AutomaticMode();
    }
}