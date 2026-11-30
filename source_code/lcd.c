// lcd.c
// Contains the functions that control the LCD in 8-bit mode.

#include <LPC21xx.h>             // Provides LPC2148 register definitions.

#include "types.h"               // Provides project-specific data types.
#include "lcd_defines.h"         // Provides LCD commands and GPIO pin positions.
#include "lcd.h"                 // Provides LCD function declarations.
#include "delay.h"               // Provides delays required for LCD timing.


// Send command to LCD
// RS=0 selects the command register; RW=0 selects write operation.
void CmdLCD(u8 cmd)
{
    IOCLR0 = (1 << LCD_RS);       // Select LCD command register.
    IOCLR0 = (1 << LCD_RW);       // Set LCD to write mode.

    IOCLR0 = (0xFF << LCD_DATA);  // Clear the previous 8-bit data on the LCD data pins.
    IOSET0 = ((u32)cmd << LCD_DATA); // Place the command bits on P0.8-P0.15.

    IOSET0 = (1 << LCD_EN);       // Make Enable HIGH to start the LCD write operation.
    delay_us(1);                  // Keep Enable HIGH briefly so the LCD can latch the command.

    IOCLR0 = (1 << LCD_EN);       // Make Enable LOW to complete the write pulse.

    delay_ms(2);                  // Allow the LCD time to execute the command.
}


// Send character to LCD
// RS=1 selects the data register; RW=0 selects write operation.
void CharLCD(u8 data)
{
    IOSET0 = (1 << LCD_RS);       // Select LCD data register to send a character.
    IOCLR0 = (1 << LCD_RW);       // Set LCD to write mode.

    IOCLR0 = (0xFF << LCD_DATA);  // Clear the previous 8-bit data on the LCD data pins.
    IOSET0 = ((u32)data << LCD_DATA); // Place the character's ASCII value on P0.8-P0.15.

    IOSET0 = (1 << LCD_EN);       // Make Enable HIGH to start the LCD write operation.
    delay_us(1);                  // Keep Enable HIGH briefly so the LCD can latch the character.

    IOCLR0 = (1 << LCD_EN);       // Make Enable LOW to complete the write pulse.

    delay_ms(2);                  // Allow the LCD time to process the character.
}


// Send string to LCD
void StrLCD(const char *p)
{
    while(*p)                     // Continue until the null character marks the end of the string.
    {
        CharLCD(*p);              // Send the current character to the LCD.
        p++;                      // Move the pointer to the next character in the string.
    }
}


// Display unsigned integer
void U32LCD(u32 num)
{
    u8 digit[10];                 // Temporarily stores decimal digits in reverse order.
    s32 i = 0;                    // Tracks how many digits have been extracted.

    if(num == 0)                  // Handle zero separately because the digit-extraction loop would not run.
    {
        CharLCD('0');             // Display zero directly.
        return;                   // No further conversion is required.
    }

    while(num > 0)                // Extract digits until the complete number is processed.
    {
        digit[i] = num % 10;      // Get the last decimal digit.
        num = num / 10;           // Remove the digit that was just extracted.
        i++;                      // Move to the next storage position.
    }

    for(i = i - 1; i >= 0; i--)   // Read the stored digits backwards to restore normal number order.
    {
        CharLCD(digit[i] + '0');  // Convert the numeric digit to its ASCII character and display it.
    }
}


// Display signed integer
void S32LCD(s32 num)
{
    if(num < 0)                   // Check whether the number is negative.
    {
        CharLCD('-');             // Display the minus sign before the digits.
        num = -num;               // Convert the value to positive for digit display.
    }

    U32LCD((u32)num);             // Reuse the unsigned-number function to display the digits.
}


// Display floating-point number
void F32LCD(f32 num, u8 nDP)
{
    u32 integerPart;              // Stores the digits before the decimal point.
    u32 fractionalPart;           // Stores the digits after the decimal point as an integer.
    u32 multiplier = 1;           // Builds 10, 100, 1000, etc., based on the number of decimal places.
    u8 i;                          // Loop counter for decimal-place processing.

    if(num < 0)                    // Check whether the floating-point value is negative.
    {
        CharLCD('-');              // Display the minus sign.
        num = -num;                // Work with the positive magnitude for conversion.
    }

    for(i = 0; i < nDP; i++)      // Calculate the scale factor for the requested decimal places.
    {
        multiplier *= 10;         // Increase the multiplier by a factor of ten.
    }

    integerPart = (u32)num;        // Extract the integer part by removing the fractional portion.

    fractionalPart =
        (u32)((num - integerPart) * multiplier + 0.5); // Scale and round the fractional part.

    if(fractionalPart >= multiplier) // Handle rounding that carries into the integer part.
    {
        integerPart++;             // Increase the integer part after the rounding carry.
        fractionalPart = 0;        // Reset the fractional part after the carry.
    }

    U32LCD(integerPart);            // Display the integer part first.

    if(nDP > 0)                     // Display a decimal point only when decimal places are requested.
    {
        CharLCD('.');               // Separate the integer and fractional parts.

        multiplier /= 10;           // Set the divisor to the first fractional digit's place value.

        for(i = 0; i < nDP; i++)    // Display each fractional digit in order.
        {
            CharLCD((fractionalPart / multiplier) + '0'); // Extract, convert and display the next digit.
            fractionalPart %= multiplier;                // Remove the digit that was just displayed.

            if(multiplier > 1)       // Avoid reducing the divisor below one.
                multiplier /= 10;   // Move to the next fractional digit's place value.
        }
    }
}


// Initialize LCD
void InitLCD(void)
{
    // Configure LCD pins as GPIO

    PINSEL0 &= 0x0000FFFF;          // Clear pin-function selections for P0.16-P0.18 so these pins act as GPIO.
    PINSEL1 &= ~0x0000003F;         // Clear pin-function selections for P0.16-P0.18 in PINSEL1 as configured by this project.

    // Configure LCD pins as output

    IODIR0 |= (0xFF << LCD_DATA);   // Set P0.8-P0.15 as outputs for the 8-bit LCD data bus.

    IODIR0 |= (1 << LCD_RS);        // Set the RS control pin as output.
    IODIR0 |= (1 << LCD_RW);        // Set the RW control pin as output.
    IODIR0 |= (1 << LCD_EN);        // Set the Enable control pin as output.

    // Initialize output pins

    IOCLR0 = (1 << LCD_RS);         // Start with the command register selected.
    IOCLR0 = (1 << LCD_RW);         // Start in write mode.
    IOCLR0 = (1 << LCD_EN);         // Keep Enable LOW when idle.

    delay_ms(20);                   // Wait for the LCD power-up time before sending instructions.

    CmdLCD(MODE_8BIT_2LINE);        // Select 8-bit interface and two-line display mode.

    CmdLCD(DSP_ON_CUR_OFF);         // Turn ON the display and hide the cursor.

    CmdLCD(CLEAR_LCD);              // Clear the display before using it.

    CmdLCD(SHIFT_CUR_RIGHT);        // Set the LCD entry mode to move the cursor right after each character.
}
