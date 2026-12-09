//kpm.c
#include <LPC21xx.h>  // Include LPC21xx.h declarations and definitions.
#include "types.h"  // Include types.h declarations and definitions.
#include "defines.h"  // Include defines.h declarations and definitions.
#include "kpm_defines.h"  // Include kpm_defines.h declarations and definitions.
#include "lcd.h"  // Include lcd.h declarations and definitions.
#include "lcd_defines.h"  // Include lcd_defines.h declarations and definitions.

//Key table : must match YOUR keypad. The project needs the digits '0'-'9'
//and the letters 'A','B','C','D' (roles are set in config.h).
//If you already edited this table for your keypad, keep YOUR table.
u8 kpmLUT[4][4]=  // Assign the calculated or selected value to u8 kpmLUT[4][4].
{  // Begin the function or control-structure block.
        {'1','2','3','A'},  // Continue the current declaration or expression.
        {'4','5','6','B'},  // Continue the current declaration or expression.
        {'7','8','9','C'},  // Continue the current declaration or expression.
        {'*','0','#','D'}  // Continue the current declaration or expression.
};  // Execute this statement as part of the current operation.

void InitKPM(void)  // Define the InitKPM() function and its implementation.
{  // Begin the function or control-structure block.
        //ground all row lines
        WRITENIBBLE(IODIR1,ROW0,15);  // Call WRITENIBBLE() to perform the named operation.
        //all col lines are input high
        //default any input & high
}  // End the current function or control-structure block.

u8 ColScan(void)  // Define the ColScan() function and its implementation.
{  // Begin the function or control-structure block.
        u8 t;  // Declare the local or global variable t.
        //returns 0 if any key is pressed, 1 if no key is pressed
        t=(READNIBBLE(IOPIN1,COL0)<15)?0:1;  // Assign the calculated or selected value to t.
        return t;  // Return t to the caller.
}  // End the current function or control-structure block.

u8 RowCheck(void)  // Define the RowCheck() function and its implementation.
{  // Begin the function or control-structure block.
        u8 r;  // Declare the local or global variable r.
        for(r=0;r<4;r++)  // Iterate using the initialization, loop condition, and update expression.
        {  // Begin the function or control-structure block.
                //ground iteratively one row
                //at a time,keeping other rows high
                WRITENIBBLE(IOPIN1,ROW0,~(1<<r));  // Call WRITENIBBLE() to perform the named operation.
                //check if key was pressed in that row
                if(!ColScan())  // Evaluate the condition before executing the following statement or block.
                        break;  // Exit the current loop or switch statement.
        }  // End the current function or control-structure block.
        //re-initialize all rows as ground
        WRITENIBBLE(IOPIN1,ROW0,0);  // Call WRITENIBBLE() to perform the named operation.
        return r;  // Return r to the caller.
}  // End the current function or control-structure block.

u8 ColCheck(void)  // Define the ColCheck() function and its implementation.
{  // Begin the function or control-structure block.
        u8 c;  // Declare the local or global variable c.
        for(c=0;c<4;c++)  // Iterate using the initialization, loop condition, and update expression.
        {  // Begin the function or control-structure block.
                if(READBIT(IOPIN1,COL0+c)==0)  // Evaluate the condition before executing the following statement or block.
                        break;  // Exit the current loop or switch statement.
        }  // End the current function or control-structure block.
        return c;  // Return c to the caller.
}  // End the current function or control-structure block.

u8 KeyScan(void)  // Define the KeyScan() function and its implementation.
{  // Begin the function or control-structure block.
        u8 r,c,keyV;  // Declare the local or global variable keyV.
        //wait for any key press
        while(ColScan());  // Repeat the following statement or block while the condition is true.
        //if any key pressed,
        //identify row in which key was pressed
        r=RowCheck();  // Assign the calculated or selected value to r.
        //identify col in which key was pressed
        c=ColCheck();  // Assign the calculated or selected value to c.
        //safety (added): key released/bounced while scanning -> no key
        if((r>3)||(c>3))  // Evaluate the condition before executing the following statement or block.
                return 0;  // Return 0 to the caller.
        //extract key value from LUT
        keyV=kpmLUT[r][c];  // Assign the calculated or selected value to keyV.

        return keyV;  // Return keyV to the caller.
}  // End the current function or control-structure block.

u32 ReadNum(void)  // Define the ReadNum() function and its implementation.
{  // Begin the function or control-structure block.
        u32 keyV,sum=0;  // Assign the calculated or selected value to u32 keyV,sum.
        while(1)  // Repeat the following statement or block while the condition is true.
        {  // Begin the function or control-structure block.
                keyV=KeyScan();  // Assign the calculated or selected value to keyV.
                if((keyV>='0') && (keyV<='9'))  // Evaluate the condition before executing the following statement or block.
                {  // Begin the function or control-structure block.
                        sum=(sum*10)+(keyV-'0');  // Assign the calculated or selected value to sum.
                        CmdLCD(GOTO_LINE2_POS0);  // Call CmdLCD() to perform the named operation.
                        U32LCD(sum);  // Call U32LCD() to perform the named operation.
                        while(ColScan()==0);  // Repeat the following statement or block while the condition is true.
                }  // End the current function or control-structure block.
                else  // Execute this alternative when the preceding condition was false.
                {  // Begin the function or control-structure block.
                        if(keyV=='C')  // Evaluate the condition before executing the following statement or block.
                        {  // Begin the function or control-structure block.
                                CmdLCD(CLEAR_LCD);  // Call CmdLCD() to perform the named operation.
                        }  // End the current function or control-structure block.
                        while(ColScan()==0);  // Repeat the following statement or block while the condition is true.
                        break;  // Exit the current loop or switch statement.
                }  // End the current function or control-structure block.
        }  // End the current function or control-structure block.
        return sum;  // Return sum to the caller.
}  // End the current function or control-structure block.

void ReadNum2(u32 *num,u8 *lastKey)  // Define the ReadNum2() function and its implementation.
{  // Begin the function or control-structure block.
        while(1)  // Repeat the following statement or block while the condition is true.
        {  // Begin the function or control-structure block.
                *lastKey=KeyScan();
                if((*lastKey>='0') && (*lastKey<='9'))  // Evaluate the condition before executing the following statement or block.
                {  // Begin the function or control-structure block.
                        *num=(*num * 10)+(*lastKey-'0');
                        CmdLCD(GOTO_LINE2_POS0);  // Call CmdLCD() to perform the named operation.
                        U32LCD(*num);  // Call U32LCD() to perform the named operation.
                        while(ColScan()==0);  // Repeat the following statement or block while the condition is true.
                }  // End the current function or control-structure block.
                else  // Execute this alternative when the preceding condition was false.
                {  // Begin the function or control-structure block.
                        if(*lastKey=='C')  // Evaluate the condition before executing the following statement or block.
                        {  // Begin the function or control-structure block.
                                CmdLCD(CLEAR_LCD);  // Call CmdLCD() to perform the named operation.
                        }  // End the current function or control-structure block.
                        while(ColScan()==0);  // Repeat the following statement or block while the condition is true.
                        break;  // Exit the current loop or switch statement.
                }  // End the current function or control-structure block.
        }  // End the current function or control-structure block.
}  // End the current function or control-structure block.
