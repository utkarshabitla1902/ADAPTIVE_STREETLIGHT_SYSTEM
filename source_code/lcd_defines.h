// lcd_defines.h
// This header stores LCD instruction values and the LPC2148 GPIO pin positions.

// LCD Commands: These values tell the LCD what operation to perform.
#define CLEAR_LCD           0x01   // Clear all characters and move the cursor to the first position.
#define RET_CUR_HOME        0x02   // Return the cursor to the first position without clearing the display.

#define SHIFT_CUR_RIGHT     0x06   // Move the cursor position to the right after writing a character.
#define SHIFT_CUR_LEFT      0x07   // Move the cursor position to the left after writing a character.

#define DSP_OFF             0x08   // Switch OFF the LCD display.
#define DSP_ON_CUR_OFF      0x0C   // Switch ON the display and keep the cursor hidden.
#define DSP_ON_CUR_ON       0x0E   // Switch ON the display and show the cursor.
#define DSP_ON_CUR_BLINK    0x0F   // Switch ON the display and make the cursor blink.

#define SHIFT_DISP_RIGHT    0x1C   // Shift the complete display contents to the right.
#define SHIFT_DISP_LEFT     0x18   // Shift the complete display contents to the left.

#define MODE_8BIT_2LINE     0x38   // Configure the LCD for 8-bit data mode and two display lines.
#define MODE_8BIT_1LINE     0x30   // Configure the LCD for 8-bit data mode and one display line.

#define GOTO_LINE1_POS0     0x80   // Set the cursor to the first position of line 1.
#define GOTO_LINE2_POS0     0xC0   // Set the cursor to the first position of line 2.

// LCD GPIO pins: These numbers represent bit positions on Port 0.
#define LCD_DATA            8      // LCD data bus uses P0.8 to P0.15 (8-bit interface).
#define LCD_RS              16     // Register Select: 0 selects command register, 1 selects data register.
#define LCD_RW              17     // Read/Write: 0 writes to the LCD; 1 reads from the LCD.
#define LCD_EN              18     // Enable pulse latches the command or character into the LCD.
