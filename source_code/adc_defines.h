#ifndef ADC_DEFINES_H
#define ADC_DEFINES_H

// ADC0 Channel 1
#define ADC_CHANNEL       1U

// P0.28 = AD0.1
// Defines the PINSEL1 bit position used to select the ADC function
#define ADC_PINSEL_SHIFT  24U

// ADC resolution: 10-bit output (0 to 1023)
#define ADC_MAX_VALUE     1023U

// ADC reference voltage: 3.3 volts
#define ADC_VREF          3.3f

// Peripheral clock frequency: 15 MHz
#define ADC_PCLK          15000000UL

// Desired ADC clock frequency: 3 MHz
#define ADC_CLK           3000000UL

// Calculate ADC clock divider from peripheral clock and desired ADC clock
#define ADC_CLKDIV        ((ADC_PCLK / ADC_CLK) - 1)

// ADC register bit positions
#define ADC_PDN_BIT       21U  // Power-down control bit
#define ADC_START_BIT     24U  // Conversion start control bits
#define ADC_DONE_BIT      31U  // Conversion completion status bit
#define ADC_RESULT_BITS   6U   // Starting bit position of ADC result

// Maximum polling count while waiting for ADC conversion
#define ADC_TIMEOUT       100000UL

#endif