#include <LPC214x.h>      // Include LPC2148 register definitions.

#include "types.h"       // Include user-defined data types.
#include "adc.h"         // Include ADC functions.
#include "adc_defines.h" // Include ADC channel definitions.


// Initialize ADC peripheral
void Init_ADC(void)
{
    // Select P0.28 as AD0.1
    PINSEL1 &= ~(3U << ADC_PINSEL_SHIFT);

    PINSEL1 |= (1U << ADC_PINSEL_SHIFT);

    // Power ON ADC0 using the peripheral power control register
    PCONP |= (1U << 12);

    // Configure ADC0
    // Set ADC clock divider and enable the ADC
    // Channel selection is performed in Read_ADC()
    AD0CR = (ADC_CLKDIV << 8) |
            (1U << ADC_PDN_BIT);
}


// Read analog input and return digital value and corresponding voltage
u8 Read_ADC(u8 chNo, u16 *dVal, f32 *eAR)
{
    u32 timeout;
    u32 adcReg;
    u32 result;

    // Accept only ADC channel 1
    if(chNo != ADC_CHANNEL)
    {
        // Set output values to zero for an unsupported channel
        *dVal = 0;
        *eAR = 0.0f;

        return 1;
    }

    // Stop any previous conversion
    AD0CR &= ~(7U << ADC_START_BIT);

    // Select ADC0 channel 1
    AD0CR &= ~0xFFU;

    AD0CR |= (1U << ADC_CHANNEL);

    // Start ADC conversion
    AD0CR |= (1U << ADC_START_BIT);

    // Initialize timeout counter
    timeout = ADC_TIMEOUT;

    // Wait until conversion completes or timeout occurs
    while(timeout > 0)
    {
        // Read ADC data register
        adcReg = AD0DR1;

        // Check whether conversion is completed
        if(adcReg & (1UL << ADC_DONE_BIT))
        {
            break;
        }

        // Decrease timeout counter during polling
        timeout--;
    }

    // Stop conversion
    AD0CR &= ~(7U << ADC_START_BIT);

    // Check whether ADC conversion timed out
    if(timeout == 0)
    {
        // Set output values to zero if conversion fails
        *dVal = 0;
        *eAR = 0.0f;

        return 0;
    }

    // Extract 10-bit ADC result from the data register
    result = (adcReg >> ADC_RESULT_BITS) &
             ADC_MAX_VALUE;

    // Store digital ADC value through the pointer
    *dVal = (u16)result;

    // Convert digital ADC value into analog voltage
    *eAR = ((f32)result * ADC_VREF) /
           ADC_MAX_VALUE;

    // Return 1 to indicate successful ADC conversion
    return 1;
}
