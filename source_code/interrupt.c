#include <LPC21xx.h>

#include "types.h"
#include "interrupt.h"

// VIC interrupt channel number for EINT0
#define EINT0_VIC_CHNO 14

// External interrupt pin number
#define EINT0_PIN      0

// Global interrupt request flag
// Used by main.c to identify when the configuration menu is requested
volatile u8 menuRequest = 0;


// Interrupt Service Routine declaration
void eint0_isr(void) __irq;


// Enable IRQ globally
// Clears the IRQ disable bit in CPSR
__asm void EnableIRQ(void)
{
    MRS R0, CPSR
    BIC R0, R0, #0x80
    MSR CPSR_c, R0
    BX LR
}


// Initialize external interrupt EINT0
void InitEINT0(void)
{
    // Configure P0.1 as input
    IODIR0 &= ~(1U << 1);

    // Configure P0.1 as EINT0 using PINSEL0
    PINSEL0 &= ~(3U << 2);
    PINSEL0 |=  (3U << 2);

    // Disable EINT0 during configuration
    VICIntEnClr = (1U << EINT0_VIC_CHNO);

    // Select IRQ mode instead of FIQ mode
    VICIntSelect &= ~(1U << EINT0_VIC_CHNO);

    // Assign the ISR address to VIC vector slot 0
    VICVectAddr0 = (u32)eint0_isr;

    // Enable vector slot 0 and assign EINT0 interrupt channel
    VICVectCntl0 = (1U << 5) | EINT0_VIC_CHNO;

    // Configure falling-edge triggering
    EXTMODE |= (1U << EINT0_PIN);
    EXTPOLAR &= ~(1U << EINT0_PIN);

    // Clear any pending external interrupt flag
    EXTINT = (1U << EINT0_PIN);

    // Reset menu request flag during initialization
    menuRequest = 0;

    // Enable EINT0 interrupt in the VIC
    VICIntEnable = (1U << EINT0_VIC_CHNO);

    // Enable IRQ globally in the processor
    EnableIRQ();
}


// EINT0 Interrupt Service Routine
// Executes automatically when the configured external interrupt occurs
void eint0_isr(void) __irq
{
    // Set the flag to request the configuration menu
    menuRequest = 1;

    // Clear external interrupt flag to acknowledge EINT0
    EXTINT = (1U << EINT0_PIN);

    // Acknowledge the interrupt to the VIC
    VICVectAddr = 0;
}