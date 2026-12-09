//lcd_defines.h
#ifndef LCD_DEFINES_H  // Start the include guard so this header is processed only once.
#define LCD_DEFINES_H  // Define LCD_DEFINES_H for use in the project.

//HD44780 Commands
#define CLEAR_LCD            0x01  // Define CLEAR_LCD for use in the project.
#define RET_CUR_HOME         0x02  // Define RET_CUR_HOME for use in the project.
#define SHIFT_CUR_RIGHT      0x06  // Define SHIFT_CUR_RIGHT for use in the project.
#define SHIFT_CUR_LEFT       0x07  // Define SHIFT_CUR_LEFT for use in the project.
#define DSP_OFF              0x08  // Define DSP_OFF for use in the project.
#define DSP_ON_CUR_OFF       0x0c  // Define DSP_ON_CUR_OFF for use in the project.
#define DSP_ON_CUR_ON        0x0E  // Define DSP_ON_CUR_ON for use in the project.
#define DSP_ON_CUR_BLINK     0x0F  // Define DSP_ON_CUR_BLINK for use in the project.
#define SHIFT_DISP_LEFT      0x10  // Define SHIFT_DISP_LEFT for use in the project.
#define SHIFT_DISP_RIGHT     0x14  // Define SHIFT_DISP_RIGHT for use in the project.
#define MODE_8BIT_1LINE      0x30  // Define MODE_8BIT_1LINE for use in the project.
#define MODE_4BIT_1LINE      0x20  // Define MODE_4BIT_1LINE for use in the project.
#define MODE_8BIT_2LINE      0x38  // Define MODE_8BIT_2LINE for use in the project.
#define MODE_4BIT_2LINE      0x28  // Define MODE_4BIT_2LINE for use in the project.
#define GOTO_LINE1_POS0      0x80  // Define GOTO_LINE1_POS0 for use in the project.
#define GOTO_LINE2_POS0      0xC0  // Define GOTO_LINE2_POS0 for use in the project.
#define GOTO_LINE3_POS0      0x94  // Define GOTO_LINE3_POS0 for use in the project.
#define GOTO_LINE4_POS0      0xD4  // Define GOTO_LINE4_POS0 for use in the project.
#define GOTO_CGRAM_START     0x40  // Define GOTO_CGRAM_START for use in the project.

//lcd connection pins
#define LCD_DATA 8//@p0.8 to p0.15
#define LCD_RS   16//@p0.16
#define LCD_RW   17//@p0.17
#define LCD_EN   18//@p0.18

#endif  // End the conditional-compilation section.
