// defines.h
// Contains macros for reading individual bits and groups of bits.

/* Read a single bit from a register or variable.
   Returns either 0 or 1. */
#define READBIT(WORD,BIT) ((WORD >> BIT) & 1U)

/* Read four consecutive bits (one nibble) starting from STARTBIT.
   Returns a 4-bit value. */
#define READNIBBLE(WORD,STARTBIT) \
        ((WORD >> STARTBIT) & 0x0FU)