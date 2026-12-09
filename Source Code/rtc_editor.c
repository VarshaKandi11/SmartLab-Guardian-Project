//rtc_editor.c
//RTC edit mode (started by RTC edit switch / EINT1).
//The clock keeps running in hardware while editing, so normal operation
//(devices, remote control) is not interrupted.
//
//LCD is 16x2, so the edit screen is:
//     TIME 10:20:30
//     DATE 19/11/2026
//Keys   : '0'-'9' overwrite digit under cursor and move forward
//         KEY_RIGHT ('B') cursor forward,  KEY_LEFT ('A') cursor back
//         KEY_ENTER ('D') validate & save, KEY_BACK ('C') exit without save
#include <LPC21xx.h>  // Include LPC21xx.h declarations and definitions.
#include "types.h"  // Include types.h declarations and definitions.
#include "config.h"  // Include config.h declarations and definitions.
#include "delay.h"  // Include delay.h declarations and definitions.
#include "lcd.h"  // Include lcd.h declarations and definitions.
#include "lcd_defines.h"  // Include lcd_defines.h declarations and definitions.
#include "interrupt.h"  // Include interrupt.h declarations and definitions.
#include "rtc.h"  // Include rtc.h declarations and definitions.
#include "ui.h"  // Include ui.h declarations and definitions.
#include "rtc_editor.h"  // Include rtc_editor.h declarations and definitions.

#define NDIGITS 14      //HH MM SS DD MM YYYY  = 2+2+2+2+2+4 digits

//LCD address of every editable digit
static const u8 editAddr[NDIGITS]=  // Assign the calculated or selected value to static const u8 editAddr[NDIGITS].
{  // Begin the function or control-structure block.
        GOTO_LINE1_POS0+5,  GOTO_LINE1_POS0+6,      //HH
        GOTO_LINE1_POS0+8,  GOTO_LINE1_POS0+9,      //MM
        GOTO_LINE1_POS0+11, GOTO_LINE1_POS0+12,     //SS
        GOTO_LINE2_POS0+5,  GOTO_LINE2_POS0+6,      //DD
        GOTO_LINE2_POS0+8,  GOTO_LINE2_POS0+9,      //MO
        GOTO_LINE2_POS0+11, GOTO_LINE2_POS0+12,  // Continue the current declaration or expression.
        GOTO_LINE2_POS0+13, GOTO_LINE2_POS0+14      //YYYY
};  // Execute this statement as part of the current operation.

//draw whole edit screen with the digits in d[]
static void RTCEdit_Draw(const u8 *d)  // Define the RTCEdit_Draw() function and its implementation.
{  // Begin the function or control-structure block.
        u8 i;  // Declare the local or global variable i.
        CmdLCD(CLEAR_LCD);  // Call CmdLCD() to perform the named operation.
        UI_SetScreen(SCREEN_OTHER);         //stop clock auto refresh
        UI_Line(GOTO_LINE1_POS0,"TIME HH:MM:SS");  // Call UI_Line() to perform the named operation.
        UI_Line(GOTO_LINE2_POS0,"DATE DD/MM/YYYY");  // Call UI_Line() to perform the named operation.
        for(i=0;i<NDIGITS;i++)  // Iterate using the initialization, loop condition, and update expression.
        {  // Begin the function or control-structure block.
                CmdLCD(editAddr[i]);  // Call CmdLCD() to perform the named operation.
                CharLCD(d[i]+'0');  // Call CharLCD() to perform the named operation.
        }  // End the current function or control-structure block.
}  // End the current function or control-structure block.

//two short help pages when edit mode starts
static u8 RTCEdit_Help(void)  // Define the RTCEdit_Help() function and its implementation.
{  // Begin the function or control-structure block.
        CmdLCD(CLEAR_LCD);  // Call CmdLCD() to perform the named operation.
        UI_SetScreen(SCREEN_OTHER);  // Call UI_SetScreen() to perform the named operation.
        UI_Line(GOTO_LINE1_POS0,"RTC EDIT MODE");  // Call UI_Line() to perform the named operation.
        UI_Line(GOTO_LINE2_POS0,"A/B:MOVE D:SAVE");  // Call UI_Line() to perform the named operation.
        if(UI_DelayEvt(1800,0))  // Evaluate the condition before executing the following statement or block.
                return 1;  // Return 1 to the caller.
        UI_Line(GOTO_LINE1_POS0,"0-9:CHANGE DIGIT");  // Call UI_Line() to perform the named operation.
        UI_Line(GOTO_LINE2_POS0,"C:EXIT");  // Call UI_Line() to perform the named operation.
        if(UI_DelayEvt(1500,0))  // Evaluate the condition before executing the following statement or block.
                return 1;  // Return 1 to the caller.
        return 0;  // Return 0 to the caller.
}  // End the current function or control-structure block.

u8 RTCEdit_Run(void)  // Define the RTCEdit_Run() function and its implementation.
{  // Begin the function or control-structure block.
        u8 d[NDIGITS];          //digit buffer
        u8 pos,key;  // Declare the local or global variable key.
        s32 h,m,s,dd,mo,y;  // Declare the local or global variable y.
        u32 hh,mi,ss,da,mon,yr;  // Declare the local or global variable yr.

        //start with the current date and time
        GetRTCTimeInfo(&h,&m,&s);  // Call GetRTCTimeInfo() to perform the named operation.
        GetRTCDateInfo(&dd,&mo,&y);  // Call GetRTCDateInfo() to perform the named operation.
        d[0]=h/10;  d[1]=h%10;  // Assign the calculated or selected value to d[0].
        d[2]=m/10;  d[3]=m%10;  // Assign the calculated or selected value to d[2].
        d[4]=s/10;  d[5]=s%10;  // Assign the calculated or selected value to d[4].
        d[6]=dd/10; d[7]=dd%10;  // Assign the calculated or selected value to d[6].
        d[8]=mo/10; d[9]=mo%10;  // Assign the calculated or selected value to d[8].
        d[10]=(y/1000)%10; d[11]=(y/100)%10;  // Assign the calculated or selected value to d[10].
        d[12]=(y/10)%10;   d[13]=y%10;  // Assign the calculated or selected value to d[12].

        //help pages (emergency can interrupt)
        if(RTCEdit_Help())  // Evaluate the condition before executing the following statement or block.
                return EDIT_ABORT;  // Return EDIT_ABORT to the caller.

        RTCEdit_Draw(d);  // Call RTCEdit_Draw() to perform the named operation.
        CmdLCD(DSP_ON_CUR_BLINK);           //blinking cursor
        pos=0;  // Assign the calculated or selected value to pos.
        CmdLCD(editAddr[pos]);  // Call CmdLCD() to perform the named operation.

        while(1)  // Repeat the following statement or block while the condition is true.
        {  // Begin the function or control-structure block.
                key=UI_WaitKey();  // Assign the calculated or selected value to key.

                //---- switch pressed while editing ----
                if(key==KEY_NONE)  // Evaluate the condition before executing the following statement or block.
                {  // Begin the function or control-structure block.
                        if(emergency_flag)  // Evaluate the condition before executing the following statement or block.
                        {  // Begin the function or control-structure block.
                                CmdLCD(DSP_ON_CUR_OFF);  // Call CmdLCD() to perform the named operation.
                                return EDIT_ABORT;  // Return EDIT_ABORT to the caller.
                        }  // End the current function or control-structure block.
                        rtc_edit_flag=0;            //pressed again : ignore
                        continue;  // Skip to the next iteration of the current loop.
                }  // End the current function or control-structure block.

                if((key>='0')&&(key<='9'))  // Evaluate the condition before executing the following statement or block.
                {  // Begin the function or control-structure block.
                        //overwrite digit under cursor, move forward
                        CmdLCD(editAddr[pos]);  // Call CmdLCD() to perform the named operation.
                        d[pos]=key-'0';  // Assign the calculated or selected value to d[pos].
                        CharLCD(key);  // Call CharLCD() to perform the named operation.
                        if(pos<(NDIGITS-1))  // Evaluate the condition before executing the following statement or block.
                                pos++;  // Increment or decrement the state or loop counter by one.
                        CmdLCD(editAddr[pos]);  // Call CmdLCD() to perform the named operation.
                }  // End the current function or control-structure block.
                else if(key==KEY_RIGHT)  // Evaluate this condition when the preceding condition was false.
                {  // Begin the function or control-structure block.
                        if(pos<(NDIGITS-1))  // Evaluate the condition before executing the following statement or block.
                                pos++;  // Increment or decrement the state or loop counter by one.
                        CmdLCD(editAddr[pos]);  // Call CmdLCD() to perform the named operation.
                }  // End the current function or control-structure block.
                else if(key==KEY_LEFT)  // Evaluate this condition when the preceding condition was false.
                {  // Begin the function or control-structure block.
                        if(pos>0)  // Evaluate the condition before executing the following statement or block.
                                pos--;  // Increment or decrement the state or loop counter by one.
                        CmdLCD(editAddr[pos]);  // Call CmdLCD() to perform the named operation.
                }  // End the current function or control-structure block.
                else if(key==KEY_BACK)  // Evaluate this condition when the preceding condition was false.
                {  // Begin the function or control-structure block.
                        CmdLCD(DSP_ON_CUR_OFF);  // Call CmdLCD() to perform the named operation.
                        return EDIT_CANCEL;  // Return EDIT_CANCEL to the caller.
                }  // End the current function or control-structure block.
                else if(key==KEY_ENTER)  // Evaluate this condition when the preceding condition was false.
                {  // Begin the function or control-structure block.
                        hh=(d[0]*10)+d[1];  // Assign the calculated or selected value to hh.
                        mi=(d[2]*10)+d[3];  // Assign the calculated or selected value to mi.
                        ss=(d[4]*10)+d[5];  // Assign the calculated or selected value to ss.
                        da=(d[6]*10)+d[7];  // Assign the calculated or selected value to da.
                        mon=(d[8]*10)+d[9];  // Assign the calculated or selected value to mon.
                        yr=(d[10]*1000)+(d[11]*100)+(d[12]*10)+d[13];  // Assign the calculated or selected value to yr.

                        CmdLCD(DSP_ON_CUR_OFF);  // Call CmdLCD() to perform the named operation.
                        if(RTC_IsDateTimeValid(hh,mi,ss,da,mon,yr))  // Evaluate the condition before executing the following statement or block.
                        {  // Begin the function or control-structure block.
                                RTC_SetDateTime(hh,mi,ss,da,mon,yr);  // Call RTC_SetDateTime() to perform the named operation.
                                CmdLCD(CLEAR_LCD);  // Call CmdLCD() to perform the named operation.
                                UI_Line(GOTO_LINE1_POS0,"RTC UPDATED!");  // Call UI_Line() to perform the named operation.
                                delay_ms(1200);  // Call delay_ms() to perform the named operation.
                                return EDIT_SAVED;  // Return EDIT_SAVED to the caller.
                        }  // End the current function or control-structure block.
                        //illegal value (e.g. hour 25, month 13, 31/02)
                        CmdLCD(CLEAR_LCD);  // Call CmdLCD() to perform the named operation.
                        UI_Line(GOTO_LINE1_POS0,"INVALID VALUE!");  // Call UI_Line() to perform the named operation.
                        delay_ms(1200);  // Call delay_ms() to perform the named operation.
                        RTCEdit_Draw(d);  // Call RTCEdit_Draw() to perform the named operation.
                        CmdLCD(DSP_ON_CUR_BLINK);  // Call CmdLCD() to perform the named operation.
                        CmdLCD(editAddr[pos]);  // Call CmdLCD() to perform the named operation.
                }  // End the current function or control-structure block.
                //other keys ignored
        }  // End the current function or control-structure block.
}  // End the current function or control-structure block.

