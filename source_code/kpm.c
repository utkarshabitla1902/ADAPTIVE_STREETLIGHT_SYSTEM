#include <LPC21xx.h>
#include "types.h"
#include "defines.h"
#include "kpm_defines.h"
#include "lcd.h"
#include "lcd_defines.h"

// Lookup table containing the keypad values for each row and column
/*
u8 kpmLUT[4][4]=
{
        {0,1,2,3},
        {4,5,6,7},
        {8,9,10,11},
        {12,13,14,15}
};
*/

// Actual keypad layout used by the application
// Each array position represents a row and column
u8 kpmLUT[4][4]=
{
        {'1','2','3','A'},
        {'4','5','6','B'},
        {'7','8','9','C'},
        {'*','0','#','D'}
};

// Initialize the keypad GPIO pins
void InitKPM(void)
{
    // Configure rows as outputs
    IODIR1 |= (0x0F << ROW0);

    // Configure columns as inputs
    IODIR1 &= ~(0x0F << COL0);

    // Initially keep all rows LOW
    IOCLR1 = (0x0F << ROW0);
}

// Check whether any key is pressed by scanning all columns
u8 ColScan(void)
{
        u8 t;
        // Return 0 when a column becomes LOW
        t=(READNIBBLE(IOPIN1,COL0)<15)?0:1;
        return t;
}

// Identify which row contains the pressed key
u8 RowCheck(void)
{
    u8 r;

    for(r = 0; r < 4; r++)
    {
        // Make all rows HIGH
        IOSET1 = (0x0F << ROW0);

        // Make selected row LOW
        IOCLR1 = (1U << (ROW0 + r));

        // Check whether any column is LOW
        if(!ColScan())
            break;
    }

    // Restore all rows LOW
    IOCLR1 = (0x0F << ROW0);

    return r;
}

// Identify the column containing the pressed key
u8 ColCheck(void)
{
        u8 c;
        for(c=0;c<4;c++)
        {
                // Check each column pin until a LOW signal is detected
                if(READBIT(IOPIN1,COL0+c)==0)
                        break;
        }
        return c;
}

// Find the pressed key using row and column scanning
u8 KeyScan(void)
{
         u8 r,c,keyV;
   // Wait for any key press
   while(ColScan());
   // If any key is pressed,
   // identify the row in which the key was pressed
   r=RowCheck();
   // Identify the column in which the key was pressed
   c=ColCheck();
   // Extract the key value from the lookup table
   keyV=kpmLUT[r][c];

   return keyV;
}

// Read a multi-digit number entered through the keypad
u32 ReadNum(void)
{
        u32 keyV,sum=0;
        while(1)
        {
                keyV=KeyScan();

                // Accept only numeric keys from 0 to 9
                if((keyV>='0') && (keyV<='9'))
                {
                        // Build the number digit by digit
                        sum=(sum*10)+(keyV-'0');

                        // Display the entered number on LCD line 2
                        CmdLCD(GOTO_LINE2_POS0);
                        U32LCD(sum);

                        // Wait until the pressed key is released
                        while(ColScan()==0);
                }
                else
                {
                        // C key clears the LCD
                        if(keyV=='C')
                        {
                                CmdLCD(CLEAR_LCD);
                        }

                        // Wait until the pressed key is released
                        while(ColScan()==0);
                        break;
                }
        }
        return sum;
}

// Read a number and also return the last pressed keypad key
void ReadNum2(u32 *num,u8 *lastKey)
{
        while(1)
        {
                // Read the pressed key and store it through the pointer
                *lastKey=KeyScan();

                // Accept only numeric keys from 0 to 9
                if((*lastKey>='0') && (*lastKey<='9'))
                {
                        // Build the number digit by digit
                        *num=(*num * 10)+(*lastKey-'0');

                        // Display the entered number on LCD line 2
                        CmdLCD(GOTO_LINE2_POS0);
                        U32LCD(*num);

                        // Wait until the pressed key is released
                        while(ColScan()==0);
                }
                else
                {
                        // C key clears the LCD
                        if(*lastKey=='C')
                        {
                                CmdLCD(CLEAR_LCD);
                        }

                        // Wait until the pressed key is released
                        while(ColScan()==0);
                        break;
                }
        }
}