#ifndef INTERRUPT_H
#define INTERRUPT_H

#include "types.h"

// Global interrupt request flag
// extern allows other files, such as main.c, to access this variable
extern volatile u8 menuRequest;

// Initialize external interrupt EINT0
void InitEINT0(void);

#endif