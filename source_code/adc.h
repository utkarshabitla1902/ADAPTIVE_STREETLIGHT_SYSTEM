#ifndef ADC_H
#define ADC_H

#include "types.h"    // Include user-defined data types.

// Initialize ADC peripheral
void Init_ADC(void);

// Read ADC value from the selected channel
// dVal stores the digital ADC result
// eAR stores the corresponding analog voltage
u8 Read_ADC(u8 chNo, u16 *dVal, f32 *eAR);

#endif
