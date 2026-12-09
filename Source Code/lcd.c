//lcd.c
#include <LPC21xx.h>  // Include LPC21xx.h declarations and definitions.
#include "lcd_defines.h"  // Include lcd_defines.h declarations and definitions.
#include "defines.h"  // Include defines.h declarations and definitions.
#include "types.h"  // Include types.h declarations and definitions.
#include "delay.h"  // Include delay.h declarations and definitions.
#include "lcd.h"  // Include lcd.h declarations and definitions.

void WriteLCD(u8 byte)  // Define the WriteLCD() function and its implementation.
{  // Begin the function or control-structure block.
        //select write operation
        IOCLR0=1<<LCD_RW;  // Drive the selected Port 0 output pins LOW.
        //place any byte on data pins d0 to d7
        WRITEBYTE(IOPIN0,LCD_DATA,byte);  // Call WRITEBYTE() to perform the named operation.
        //provide high to low pulse for latching
        IOSET0=1<<LCD_EN;  // Drive the selected Port 0 output pins HIGH.
        delay_us(1);  // Call delay_us() to perform the named operation.
        IOCLR0=1<<LCD_EN;  // Drive the selected Port 0 output pins LOW.
        delay_ms(2);  // Call delay_ms() to perform the named operation.
}  // End the current function or control-structure block.

void CmdLCD(u8 cmd)  // Define the CmdLCD() function and its implementation.
{  // Begin the function or control-structure block.
        //select cmd register
        IOCLR0=1<<LCD_RS;  // Drive the selected Port 0 output pins LOW.
        //write any cmd to lcd
        WriteLCD(cmd);  // Call WriteLCD() to perform the named operation.
}  // End the current function or control-structure block.

void InitLCD(void)  // Define the InitLCD() function and its implementation.
{  // Begin the function or control-structure block.
        //cfg lcd connection gpio output pins
        IODIR0|=(0xFF<<LCD_DATA)|(1<<LCD_RS)|  // Set the selected bits in IODIR0 while preserving all other bits.
                (1<<LCD_RW)|(1<<LCD_EN);  // Execute this statement as part of the current operation.
        //power on delay
        delay_ms(15);  // Call delay_ms() to perform the named operation.
        CmdLCD(0x30);  // Call CmdLCD() to perform the named operation.
        delay_ms(4);  // Call delay_ms() to perform the named operation.
        delay_us(100);  // Call delay_us() to perform the named operation.
        CmdLCD(0x30);  // Call CmdLCD() to perform the named operation.
        delay_us(100);  // Call delay_us() to perform the named operation.
        CmdLCD(0x30);  // Call CmdLCD() to perform the named operation.
        CmdLCD(MODE_8BIT_2LINE);  // Call CmdLCD() to perform the named operation.
        CmdLCD(DSP_ON_CUR_OFF);  // Call CmdLCD() to perform the named operation.
        CmdLCD(CLEAR_LCD);  // Call CmdLCD() to perform the named operation.
        CmdLCD(SHIFT_CUR_RIGHT);  // Call CmdLCD() to perform the named operation.
}  // End the current function or control-structure block.

void CharLCD(u8 asciiVal)  // Define the CharLCD() function and its implementation.
{  // Begin the function or control-structure block.
        //select data register
        IOSET0=1<<LCD_RS;  // Drive the selected Port 0 output pins HIGH.
        //write to ddram via data register
        WriteLCD(asciiVal);  // Call WriteLCD() to perform the named operation.
}  // End the current function or control-structure block.

void StrLCD(s8 *s)  // Define the StrLCD() function and its implementation.
{  // Begin the function or control-structure block.
        while(*s)  // Repeat the following statement or block while the condition is true.
                CharLCD(*s++);  // Call CharLCD() to perform the named operation.
}  // End the current function or control-structure block.

void U32LCD(u32 n)  // Define the U32LCD() function and its implementation.
{  // Begin the function or control-structure block.
        s32 i=0;        u8 a[10];  // Assign the calculated or selected value to s32 i.
        if(n==0)  // Evaluate the condition before executing the following statement or block.
        {  // Begin the function or control-structure block.
                CharLCD('0');  // Call CharLCD() to perform the named operation.
        }  // End the current function or control-structure block.
        else  // Execute this alternative when the preceding condition was false.
        {  // Begin the function or control-structure block.
                while(n>0)  // Repeat the following statement or block while the condition is true.
                {  // Begin the function or control-structure block.
                        a[i++]=(n%10)+48;  // Assign the calculated or selected value to a[i++].
                        n/=10;  // Update n using the specified compound assignment.
                }  // End the current function or control-structure block.
                for(--i;i>=0;i--)  // Iterate using the initialization, loop condition, and update expression.
                {  // Begin the function or control-structure block.
                        CharLCD(a[i]);  // Call CharLCD() to perform the named operation.
                }  // End the current function or control-structure block.
        }  // End the current function or control-structure block.
}  // End the current function or control-structure block.

void S32LCD(s32 n)  // Define the S32LCD() function and its implementation.
{  // Begin the function or control-structure block.
        if(n<0)  // Evaluate the condition before executing the following statement or block.
        {  // Begin the function or control-structure block.
                CharLCD('-');  // Call CharLCD() to perform the named operation.
                n=-n;  // Assign the calculated or selected value to n.
        }  // End the current function or control-structure block.
        U32LCD(n);  // Call U32LCD() to perform the named operation.
}  // End the current function or control-structure block.

void F32LCD(f32 fn,u8 nDP)  // Define the F32LCD() function and its implementation.
{  // Begin the function or control-structure block.
        u32 n,i;  // Declare the local or global variable i.
        if(fn<0.0)  // Evaluate the condition before executing the following statement or block.
        {  // Begin the function or control-structure block.
                CharLCD('-');  // Call CharLCD() to perform the named operation.
                fn=-fn;  // Assign the calculated or selected value to fn.
        }  // End the current function or control-structure block.
        n=fn;  // Assign the calculated or selected value to n.
        U32LCD(n);  // Call U32LCD() to perform the named operation.
        CharLCD('.');  // Call CharLCD() to perform the named operation.
        for(i=0;i<nDP;i++)  // Iterate using the initialization, loop condition, and update expression.
        {  // Begin the function or control-structure block.
                fn=(fn-n) * 10;  // Assign the calculated or selected value to fn.
                n=fn;  // Assign the calculated or selected value to n.
                CharLCD(n+48);  // Call CharLCD() to perform the named operation.
        }  // End the current function or control-structure block.
}  // End the current function or control-structure block.

void BuildCGRAM(const u8 *p,u8 nBytes)  // Define the BuildCGRAM() function and its implementation.
{  // Begin the function or control-structure block.
        u32 i;  // Declare the local or global variable i.
        CmdLCD(GOTO_CGRAM_START);  // Call CmdLCD() to perform the named operation.
        IOCLR0=1<<LCD_RW;  // Drive the selected Port 0 output pins LOW.
        IOSET0=1<<LCD_RS;  // Drive the selected Port 0 output pins HIGH.
        for(i=0;i<nBytes;i++)  // Iterate using the initialization, loop condition, and update expression.
        {  // Begin the function or control-structure block.
                //write to cgram via  data reg
                WriteLCD(p[i]);  // Call WriteLCD() to perform the named operation.
        }  // End the current function or control-structure block.
        //return back ddram
        CmdLCD(GOTO_LINE1_POS0);  // Call CmdLCD() to perform the named operation.
}  // End the current function or control-structure block.
