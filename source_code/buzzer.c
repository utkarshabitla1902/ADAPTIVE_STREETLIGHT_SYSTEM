#include <LPC21xx.h>

#include "buzzer.h"
#include "delay.h"

// Define P1.24 as the buzzer control pin
#define BUZZER_PIN (1U << 24)


// Initialize buzzer
void InitBuzzer(void)
{
    // Configure P1.24 as GPIO
    PINSEL2 = 0;

    // Configure P1.24 as output
    IODIR1 |= BUZZER_PIN;

    // Initially buzzer OFF
    IOCLR1 = BUZZER_PIN;
}


// Switch buzzer ON
void BuzzerON(void)
{
    // Set P1.24 HIGH to activate the buzzer
    IOSET1 = BUZZER_PIN;
}


// Switch buzzer OFF
void BuzzerOFF(void)
{
    // Set P1.24 LOW to deactivate the buzzer
    IOCLR1 = BUZZER_PIN;
}


// Generate one short beep
void BuzzerBeep(void)
{
    // Turn ON the buzzer
    BuzzerON();

    // Keep buzzer ON for 150 milliseconds
    delay_ms(150);

    // Turn OFF the buzzer
    BuzzerOFF();
}


// Generate two short beeps
void BuzzerDoubleBeep(void)
{
    // Generate the first beep
    BuzzerBeep();

    // Keep a gap between the two beeps
    delay_ms(150);

    // Generate the second beep
    BuzzerBeep();
}


// Generate warning sound
void BuzzerFaultAlert(void)
{
    // First warning beep
    BuzzerON();
    delay_ms(300);

    BuzzerOFF();
    delay_ms(200);

    // Second warning beep
    BuzzerON();
    delay_ms(300);

    BuzzerOFF();
}
