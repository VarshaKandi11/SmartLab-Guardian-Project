//ui.c
//LCD (16 columns x 2 lines, JHD 162A) screens and key reading.
//All text shown to the user is created here.
//
//  every line is max 16 characters :  "1234567890123456"
//
//  LOGIN  :  L1 ENTER PWD: ____        L2 TRIES LEFT: 3
//  ACTIVE :  L1 D1:ON  D2:OFF          L2 10:25:30 19/11
//  CLOCK  :  L1 HH:MM:SS  FRI          L2 DD/MM/YYYY
#include <LPC21xx.h>  // Include LPC21xx.h declarations and definitions.
#include "types.h"  // Include types.h declarations and definitions.
#include "defines.h"  // Include defines.h declarations and definitions.
#include "config.h"  // Include config.h declarations and definitions.
#include "delay.h"  // Include delay.h declarations and definitions.
#include "lcd.h"  // Include lcd.h declarations and definitions.
#include "lcd_defines.h"  // Include lcd_defines.h declarations and definitions.
#include "kpm.h"  // Include kpm.h declarations and definitions.
#include "rtc.h"  // Include rtc.h declarations and definitions.
#include "device.h"  // Include device.h declarations and definitions.
#include "interrupt.h"  // Include interrupt.h declarations and definitions.
#include "ir.h"  // Include ir.h declarations and definitions.
#include "remote.h"  // Include remote.h declarations and definitions.
#include "ui.h"  // Include ui.h declarations and definitions.

#define LCD_COLS    16  // Define LCD_COLS for use in the project.
#define PWD_COL     11      //password field starts at column 11 of its line

static u8 ui_screen=SCREEN_NONE;           //screen currently on LCD
static u8 ui_cursorAddr=GOTO_LINE1_POS0;   //where the cursor must stay
static u8 ui_pwdLine=GOTO_LINE1_POS0;      //line that holds the password field
static u8 ui_msgLine=GOTO_LINE2_POS0;      //line used for short messages
static u8 ui_lastSec=99;                   //last second drawn on LCD
static u8 ui_lastD1=2;                     //last device states drawn (2=unknown)
static u8 ui_lastD2=2;  // Assign the calculated or selected value to static u8 ui_lastD2.

static cs8 week[7][4]={"SUN","MON","TUE","WED","THU","FRI","SAT"};  // Assign the calculated or selected value to static cs8 week[7][4].

//------------------------------------------------------------------
// basic helpers
//------------------------------------------------------------------
void UI_SetScreen(u8 screen)  // Define the UI_SetScreen() function and its implementation.
{  // Begin the function or control-structure block.
        ui_screen=screen;  // Assign the calculated or selected value to ui_screen.
        ui_lastSec=99;          //force clock redraw
        ui_lastD1=2;            //force status redraw
        ui_lastD2=2;  // Assign the calculated or selected value to ui_lastD2.
}  // End the current function or control-structure block.

//move LCD cursor and remember the place
void UI_Goto(u8 lcdAddr)  // Define the UI_Goto() function and its implementation.
{  // Begin the function or control-structure block.
        CmdLCD(lcdAddr);  // Call CmdLCD() to perform the named operation.
        ui_cursorAddr=lcdAddr;  // Assign the calculated or selected value to ui_cursorAddr.
}  // End the current function or control-structure block.

//print a string at current cursor position
void UI_Put(cs8 *s)  // Define the UI_Put() function and its implementation.
{  // Begin the function or control-structure block.
        while(*s)  // Repeat the following statement or block while the condition is true.
                CharLCD(*s++);  // Call CharLCD() to perform the named operation.
}  // End the current function or control-structure block.

//print two digit number (00-99)
static void UI_Put2(u32 n)  // Define the UI_Put2() function and its implementation.
{  // Begin the function or control-structure block.
        CharLCD(((n/10)%10)+'0');  // Call CharLCD() to perform the named operation.
        CharLCD((n%10)+'0');  // Call CharLCD() to perform the named operation.
}  // End the current function or control-structure block.

//write text on a full line, rest of the line is cleared with spaces
void UI_Line(u8 lineAddr,cs8 *text)  // Define the UI_Line() function and its implementation.
{  // Begin the function or control-structure block.
        u8 n;  // Declare the local or global variable n.
        n=0;  // Assign the calculated or selected value to n.
        CmdLCD(lineAddr);  // Call CmdLCD() to perform the named operation.
        while((*text)&&(n<LCD_COLS))  // Repeat the following statement or block while the condition is true.
        {  // Begin the function or control-structure block.
                CharLCD(*text++);  // Call CharLCD() to perform the named operation.
                n++;  // Increment or decrement the state or loop counter by one.
        }  // End the current function or control-structure block.
        while(n<LCD_COLS)  // Repeat the following statement or block while the condition is true.
        {  // Begin the function or control-structure block.
                CharLCD(' ');  // Call CharLCD() to perform the named operation.
                n++;  // Increment or decrement the state or loop counter by one.
        }  // End the current function or control-structure block.
}  // End the current function or control-structure block.

//write  text1 + one digit + text2  on a full line
static void UI_LineDigit(u8 lineAddr,cs8 *t1,u8 digit,cs8 *t2)  // Define the UI_LineDigit() function and its implementation.
{  // Begin the function or control-structure block.
        u8 n;  // Declare the local or global variable n.
        n=0;  // Assign the calculated or selected value to n.
        CmdLCD(lineAddr);  // Call CmdLCD() to perform the named operation.
        while(*t1)  // Repeat the following statement or block while the condition is true.
        {  // Begin the function or control-structure block.
                CharLCD(*t1++);  // Call CharLCD() to perform the named operation.
                n++;  // Increment or decrement the state or loop counter by one.
        }  // End the current function or control-structure block.
        CharLCD(digit+'0');  // Call CharLCD() to perform the named operation.
        n++;  // Increment or decrement the state or loop counter by one.
        while(*t2)  // Repeat the following statement or block while the condition is true.
        {  // Begin the function or control-structure block.
                CharLCD(*t2++);  // Call CharLCD() to perform the named operation.
                n++;  // Increment or decrement the state or loop counter by one.
        }  // End the current function or control-structure block.
        while(n<LCD_COLS)  // Repeat the following statement or block while the condition is true.
        {  // Begin the function or control-structure block.
                CharLCD(' ');  // Call CharLCD() to perform the named operation.
                n++;  // Increment or decrement the state or loop counter by one.
        }  // End the current function or control-structure block.
}  // End the current function or control-structure block.

//short message on the message line of the current screen
void UI_ShowMsg(cs8 *text)  // Define the UI_ShowMsg() function and its implementation.
{  // Begin the function or control-structure block.
        UI_Line(ui_msgLine,text);  // Call UI_Line() to perform the named operation.
}  // End the current function or control-structure block.

//------------------------------------------------------------------
// clock and device status (auto refreshed)
//------------------------------------------------------------------
//CLOCK screen : line1 HH:MM:SS  DAY     line2 DD/MM/YYYY
static void UI_DrawClockFull(void)  // Define the UI_DrawClockFull() function and its implementation.
{  // Begin the function or control-structure block.
        s32 h,m,s,d,mo,y,dw;  // Declare the local or global variable dw.
        GetRTCTimeInfo(&h,&m,&s);  // Call GetRTCTimeInfo() to perform the named operation.
        GetRTCDateInfo(&d,&mo,&y);  // Call GetRTCDateInfo() to perform the named operation.
        GetRTCDay(&dw);  // Call GetRTCDay() to perform the named operation.
        if(dw<0 || dw>6)  // Evaluate the condition before executing the following statement or block.
                dw=0;  // Assign the calculated or selected value to dw.

        CmdLCD(GOTO_LINE1_POS0);  // Call CmdLCD() to perform the named operation.
        UI_Put2(h);  // Call UI_Put2() to perform the named operation.
        CharLCD(':');  // Call CharLCD() to perform the named operation.
        UI_Put2(m);  // Call UI_Put2() to perform the named operation.
        CharLCD(':');  // Call CharLCD() to perform the named operation.
        UI_Put2(s);  // Call UI_Put2() to perform the named operation.
        UI_Put("  ");  // Call UI_Put() to perform the named operation.
        UI_Put(week[dw]);  // Call UI_Put() to perform the named operation.
        UI_Put("   ");  // Call UI_Put() to perform the named operation.

        CmdLCD(GOTO_LINE2_POS0);  // Call CmdLCD() to perform the named operation.
        UI_Put2(d);  // Call UI_Put2() to perform the named operation.
        CharLCD('/');  // Call CharLCD() to perform the named operation.
        UI_Put2(mo);  // Call UI_Put2() to perform the named operation.
        CharLCD('/');  // Call CharLCD() to perform the named operation.
        U32LCD(y);  // Call U32LCD() to perform the named operation.
        UI_Put("      ");  // Call UI_Put() to perform the named operation.
        ui_lastSec=s;  // Assign the calculated or selected value to ui_lastSec.
}  // End the current function or control-structure block.

//ACTIVE screen : line2  HH:MM:SS DD/MM
static void UI_DrawClockActive(void)  // Define the UI_DrawClockActive() function and its implementation.
{  // Begin the function or control-structure block.
        s32 h,m,s,d,mo,y;  // Declare the local or global variable y.
        GetRTCTimeInfo(&h,&m,&s);  // Call GetRTCTimeInfo() to perform the named operation.
        GetRTCDateInfo(&d,&mo,&y);  // Call GetRTCDateInfo() to perform the named operation.

        CmdLCD(GOTO_LINE2_POS0);  // Call CmdLCD() to perform the named operation.
        UI_Put2(h);  // Call UI_Put2() to perform the named operation.
        CharLCD(':');  // Call CharLCD() to perform the named operation.
        UI_Put2(m);  // Call UI_Put2() to perform the named operation.
        CharLCD(':');  // Call CharLCD() to perform the named operation.
        UI_Put2(s);  // Call UI_Put2() to perform the named operation.
        CharLCD(' ');  // Call CharLCD() to perform the named operation.
        UI_Put2(d);  // Call UI_Put2() to perform the named operation.
        CharLCD('/');  // Call CharLCD() to perform the named operation.
        UI_Put2(mo);  // Call UI_Put2() to perform the named operation.
        UI_Put("  ");  // Call UI_Put() to perform the named operation.
        ui_lastSec=s;  // Assign the calculated or selected value to ui_lastSec.
}  // End the current function or control-structure block.

//redraw clock only when the second changed, then restore the cursor
static void UI_UpdateClock(void)  // Define the UI_UpdateClock() function and its implementation.
{  // Begin the function or control-structure block.
        if(SEC==ui_lastSec)  // Evaluate the condition before executing the following statement or block.
                return;  // Return control to the caller.
        if(ui_screen==SCREEN_CLOCK)  // Evaluate the condition before executing the following statement or block.
        {  // Begin the function or control-structure block.
                UI_DrawClockFull();  // Call UI_DrawClockFull() to perform the named operation.
                CmdLCD(ui_cursorAddr);  // Call CmdLCD() to perform the named operation.
        }  // End the current function or control-structure block.
        else if(ui_screen==SCREEN_ACTIVE)  // Evaluate this condition when the preceding condition was false.
        {  // Begin the function or control-structure block.
                UI_DrawClockActive();  // Call UI_DrawClockActive() to perform the named operation.
                CmdLCD(ui_cursorAddr);  // Call CmdLCD() to perform the named operation.
        }  // End the current function or control-structure block.
}  // End the current function or control-structure block.

//ACTIVE screen : line1  D1:ON  D2:OFF
static void UI_DrawDevices(u8 a,u8 b)  // Define the UI_DrawDevices() function and its implementation.
{  // Begin the function or control-structure block.
        CmdLCD(GOTO_LINE1_POS0);  // Call CmdLCD() to perform the named operation.
        UI_Put("D1:");  // Call UI_Put() to perform the named operation.
        UI_Put(a?"ON ":"OFF");  // Call UI_Put() to perform the named operation.
        UI_Put(" D2:");  // Call UI_Put() to perform the named operation.
        UI_Put(b?"ON ":"OFF");  // Call UI_Put() to perform the named operation.
        UI_Put("   ");  // Call UI_Put() to perform the named operation.
        ui_lastD1=a;  // Assign the calculated or selected value to ui_lastD1.
        ui_lastD2=b;  // Assign the calculated or selected value to ui_lastD2.
}  // End the current function or control-structure block.

//redraw device status when a device changed (keypad / IR / emergency)
static void UI_UpdateDevices(void)  // Define the UI_UpdateDevices() function and its implementation.
{  // Begin the function or control-structure block.
        u8 a,b;  // Declare the local or global variable b.
        if(ui_screen!=SCREEN_ACTIVE)  // Evaluate the condition before executing the following statement or block.
                return;  // Return control to the caller.
        a=Dev_Get(DEV1);  // Assign the calculated or selected value to a.
        b=Dev_Get(DEV2);  // Assign the calculated or selected value to b.
        if((a==ui_lastD1)&&(b==ui_lastD2))  // Evaluate the condition before executing the following statement or block.
                return;  // Return control to the caller.
        UI_DrawDevices(a,b);  // Call UI_DrawDevices() to perform the named operation.
        CmdLCD(ui_cursorAddr);  // Call CmdLCD() to perform the named operation.
}  // End the current function or control-structure block.

//------------------------------------------------------------------
// screens
//------------------------------------------------------------------
//start-up : two pages
void UI_Splash(void)  // Define the UI_Splash() function and its implementation.
{  // Begin the function or control-structure block.
        CmdLCD(CLEAR_LCD);  // Call CmdLCD() to perform the named operation.
        UI_SetScreen(SCREEN_OTHER);  // Call UI_SetScreen() to perform the named operation.
        UI_Line(GOTO_LINE1_POS0,"SMART LAB");  // Call UI_Line() to perform the named operation.
        UI_Line(GOTO_LINE2_POS0,"GUARDIAN");  // Call UI_Line() to perform the named operation.
        delay_ms(1000);  // Call delay_ms() to perform the named operation.
        UI_Line(GOTO_LINE1_POS0,"SECURE+AUTOMATED");  // Call UI_Line() to perform the named operation.
        UI_Line(GOTO_LINE2_POS0,"LAB CONTROL SYS");  // Call UI_Line() to perform the named operation.
        delay_ms(1000);  // Call delay_ms() to perform the named operation.
}  // End the current function or control-structure block.

//show live date & time for 'ms' milliseconds
void UI_ShowTimeScreen(u32 ms)  // Define the UI_ShowTimeScreen() function and its implementation.
{  // Begin the function or control-structure block.
        u32 i;  // Declare the local or global variable i.
        CmdLCD(CLEAR_LCD);  // Call CmdLCD() to perform the named operation.
        UI_SetScreen(SCREEN_CLOCK);  // Call UI_SetScreen() to perform the named operation.
        UI_DrawClockFull();  // Call UI_DrawClockFull() to perform the named operation.
        for(i=0;i<(ms/10);i++)  // Iterate using the initialization, loop condition, and update expression.
        {  // Begin the function or control-structure block.
                delay_ms(10);  // Call delay_ms() to perform the named operation.
                UI_UpdateClock();  // Call UI_UpdateClock() to perform the named operation.
        }  // End the current function or control-structure block.
}  // End the current function or control-structure block.

//login screen : prompt + password field (line1), tries (line2)
void UI_ShowLogin(cs8 *prompt,u8 triesLeft)  // Define the UI_ShowLogin() function and its implementation.
{  // Begin the function or control-structure block.
        if(ui_screen!=SCREEN_LOGIN)  // Evaluate the condition before executing the following statement or block.
        {  // Begin the function or control-structure block.
                CmdLCD(CLEAR_LCD);  // Call CmdLCD() to perform the named operation.
                UI_SetScreen(SCREEN_LOGIN);  // Call UI_SetScreen() to perform the named operation.
        }  // End the current function or control-structure block.
        ui_pwdLine=GOTO_LINE1_POS0;  // Assign the calculated or selected value to ui_pwdLine.
        ui_msgLine=GOTO_LINE2_POS0;  // Assign the calculated or selected value to ui_msgLine.
        UI_Line(GOTO_LINE1_POS0,prompt);  // Call UI_Line() to perform the named operation.
        UI_ShowTries(triesLeft);  // Call UI_ShowTries() to perform the named operation.
}  // End the current function or control-structure block.

//TRIES LEFT: n
void UI_ShowTries(u8 triesLeft)  // Define the UI_ShowTries() function and its implementation.
{  // Begin the function or control-structure block.
        UI_LineDigit(ui_msgLine,"TRIES LEFT: ",triesLeft,"");  // Call UI_LineDigit() to perform the named operation.
}  // End the current function or control-structure block.

//WRONG 2 TRY LEFT
void UI_ShowWrong(u8 triesLeft)  // Define the UI_ShowWrong() function and its implementation.
{  // Begin the function or control-structure block.
        UI_LineDigit(ui_msgLine,"WRONG ",triesLeft," TRY LEFT");  // Call UI_LineDigit() to perform the named operation.
}  // End the current function or control-structure block.

//ENTER 4 DIGITS!
void UI_ShowTooShort(void)  // Define the UI_ShowTooShort() function and its implementation.
{  // Begin the function or control-structure block.
        UI_LineDigit(ui_msgLine,"ENTER ",PWD_LEN," DIGITS!");  // Call UI_LineDigit() to perform the named operation.
}  // End the current function or control-structure block.

//blocked screen with countdown
void UI_ShowLocked(u8 secLeft)  // Define the UI_ShowLocked() function and its implementation.
{  // Begin the function or control-structure block.
        UI_SetScreen(SCREEN_OTHER);  // Call UI_SetScreen() to perform the named operation.
        UI_Line(GOTO_LINE1_POS0,"ACCESS BLOCKED");  // Call UI_Line() to perform the named operation.
        CmdLCD(GOTO_LINE2_POS0);  // Call CmdLCD() to perform the named operation.
        UI_Put("TRY AGAIN IN ");  // Call UI_Put() to perform the named operation.
        UI_Put2(secLeft);  // Call UI_Put2() to perform the named operation.
        UI_Put("S");  // Call UI_Put() to perform the named operation.
}  // End the current function or control-structure block.

void UI_ShowGranted(void)  // Define the UI_ShowGranted() function and its implementation.
{  // Begin the function or control-structure block.
        CmdLCD(CLEAR_LCD);  // Call CmdLCD() to perform the named operation.
        UI_SetScreen(SCREEN_OTHER);  // Call UI_SetScreen() to perform the named operation.
        UI_Line(GOTO_LINE1_POS0,"ACCESS GRANTED");  // Call UI_Line() to perform the named operation.
        UI_Line(GOTO_LINE2_POS0,"WELCOME");  // Call UI_Line() to perform the named operation.
}  // End the current function or control-structure block.

//correct password but outside lab hours (page 1)
void UI_ShowDenied(void)  // Define the UI_ShowDenied() function and its implementation.
{  // Begin the function or control-structure block.
        CmdLCD(CLEAR_LCD);  // Call CmdLCD() to perform the named operation.
        UI_SetScreen(SCREEN_OTHER);  // Call UI_SetScreen() to perform the named operation.
        UI_Line(GOTO_LINE1_POS0,"ACCESS DENIED");  // Call UI_Line() to perform the named operation.
        UI_Line(GOTO_LINE2_POS0,"OUTSIDE HOURS");  // Call UI_Line() to perform the named operation.
}  // End the current function or control-structure block.

//lab opening hours (page 2)
void UI_ShowOpenHours(void)  // Define the UI_ShowOpenHours() function and its implementation.
{  // Begin the function or control-structure block.
        CmdLCD(CLEAR_LCD);  // Call CmdLCD() to perform the named operation.
        UI_SetScreen(SCREEN_OTHER);  // Call UI_SetScreen() to perform the named operation.
        UI_Line(GOTO_LINE1_POS0,"LAB OPEN HOURS");  // Call UI_Line() to perform the named operation.
        CmdLCD(GOTO_LINE2_POS0);  // Call CmdLCD() to perform the named operation.
        UI_Put2(LAB_OPEN_HOUR);  // Call UI_Put2() to perform the named operation.
        CharLCD(':');  // Call CharLCD() to perform the named operation.
        UI_Put2(LAB_OPEN_MIN);  // Call UI_Put2() to perform the named operation.
        UI_Put(" TO ");  // Call UI_Put() to perform the named operation.
        UI_Put2(LAB_CLOSE_HOUR);  // Call UI_Put2() to perform the named operation.
        CharLCD(':');  // Call CharLCD() to perform the named operation.
        UI_Put2(LAB_CLOSE_MIN);  // Call UI_Put2() to perform the named operation.
}  // End the current function or control-structure block.

//main screen after login : device status + clock
void UI_ShowActive(void)  // Define the UI_ShowActive() function and its implementation.
{  // Begin the function or control-structure block.
        CmdLCD(CLEAR_LCD);  // Call CmdLCD() to perform the named operation.
        UI_SetScreen(SCREEN_ACTIVE);  // Call UI_SetScreen() to perform the named operation.
        UI_DrawDevices(Dev_Get(DEV1),Dev_Get(DEV2));  // Call UI_DrawDevices() to perform the named operation.
        UI_DrawClockActive();  // Call UI_DrawClockActive() to perform the named operation.
        UI_Goto(GOTO_LINE2_POS0+15);  // Call UI_Goto() to perform the named operation.
}  // End the current function or control-structure block.

//lab hours finished while user was logged in
void UI_ShowLabClosed(void)  // Define the UI_ShowLabClosed() function and its implementation.
{  // Begin the function or control-structure block.
        CmdLCD(CLEAR_LCD);  // Call CmdLCD() to perform the named operation.
        UI_SetScreen(SCREEN_OTHER);  // Call UI_SetScreen() to perform the named operation.
        UI_Line(GOTO_LINE1_POS0,"LAB CLOSED");  // Call UI_Line() to perform the named operation.
        UI_Line(GOTO_LINE2_POS0,"DEVICES OFF");  // Call UI_Line() to perform the named operation.
}  // End the current function or control-structure block.

//emergency : header on line1, message on line2
void UI_ShowEmergency(void)  // Define the UI_ShowEmergency() function and its implementation.
{  // Begin the function or control-structure block.
        CmdLCD(CLEAR_LCD);  // Call CmdLCD() to perform the named operation.
        UI_SetScreen(SCREEN_OTHER);  // Call UI_SetScreen() to perform the named operation.
        UI_ShowEmergencyHeader();  // Call UI_ShowEmergencyHeader() to perform the named operation.
        UI_Line(GOTO_LINE2_POS0,"ALL DEVICES OFF");  // Call UI_Line() to perform the named operation.
}  // End the current function or control-structure block.
void UI_ShowEmergencyHeader(void)  // Define the UI_ShowEmergencyHeader() function and its implementation.
{  // Begin the function or control-structure block.
        UI_Line(GOTO_LINE1_POS0,"!!!EMERGENCY!!!");  // Call UI_Line() to perform the named operation.
}  // End the current function or control-structure block.

//draw password field : '*' for typed digits, '_' for empty
//cursor is placed on the next digit
void UI_PwdShow(u8 count)  // Define the UI_PwdShow() function and its implementation.
{  // Begin the function or control-structure block.
        u8 i;  // Declare the local or global variable i.
        CmdLCD(ui_pwdLine+PWD_COL);  // Call CmdLCD() to perform the named operation.
        for(i=0;i<PWD_LEN;i++)  // Iterate using the initialization, loop condition, and update expression.
                CharLCD((i<count)?'*':'_');  // Call CharLCD() to perform the named operation.
        UI_Goto(ui_pwdLine+PWD_COL+count);  // Call UI_Goto() to perform the named operation.
}  // End the current function or control-structure block.

//------------------------------------------------------------------
// keypad with background jobs
//------------------------------------------------------------------
/*
One pass of the "idle jobs", returns the key if one was pressed.
 - IR remote frame decoding (device toggling)
 - clock refresh, device status refresh
 - keypad scanning with debounce
returns KEY_NONE when no key
*/
u8 UI_PollKey(void)  // Poll the IR receiver, refresh the display, and scan the keypad once.
{  // Begin the function or control-structure block.
        u8 key;  // Declare the local or global variable key.
        key=KEY_NONE;  // Assign the calculated or selected value to key.

        if(IR_Detect())  // Evaluate the condition before executing the following statement or block.
                Remote_Process();  // Call Remote_Process() to perform the named operation.

        UI_UpdateClock();  // Call UI_UpdateClock() to perform the named operation.
        UI_UpdateDevices();  // Call UI_UpdateDevices() to perform the named operation.

        //ColScan() returns 0 when a key is pressed
        if(ColScan()==0)  // Evaluate the condition before executing the following statement or block.
        {  // Begin the function or control-structure block.
                delay_ms(KEY_DEBOUNCE_MS);  // Call delay_ms() to perform the named operation.
                if(ColScan()==0)  // Evaluate the condition before executing the following statement or block.
                {  // Begin the function or control-structure block.
                        key=KeyScan();  // Assign the calculated or selected value to key.
                        //wait for key release (leave if emergency comes)
                        while((ColScan()==0)&&(emergency_flag==0));  // Repeat the following statement or block while the condition is true.
                        delay_ms(KEY_DEBOUNCE_MS);  // Call delay_ms() to perform the named operation.
                }  // End the current function or control-structure block.
        }  // End the current function or control-structure block.
        return key;  // Return key to the caller.
}  // End the current function or control-structure block.

//wait for a key. returns KEY_NONE if emergency / RTC edit switch is pressed
u8 UI_WaitKey(void)  // Wait for a keypad key or an interrupt-driven event.
{  // Begin the function or control-structure block.
        u8 key;  // Declare the local or global variable key.
        while(1)  // Repeat the following statement or block while the condition is true.
        {  // Begin the function or control-structure block.
                key=UI_PollKey();  // Assign the calculated or selected value to key.
                if(key!=KEY_NONE)  // Evaluate the condition before executing the following statement or block.
                        return key;  // Return key to the caller.
                if(emergency_flag||rtc_edit_flag)  // Evaluate the condition before executing the following statement or block.
                        return KEY_NONE;  // Return KEY_NONE to the caller.
        }  // End the current function or control-structure block.
}  // End the current function or control-structure block.

//delay in 10ms steps. returns 1 if emergency (or RTC edit when
//watchEdit=1) switch was pressed during the delay
u8 UI_DelayEvt(u32 ms,u8 watchEdit)  // Define the UI_DelayEvt() function and its implementation.
{  // Begin the function or control-structure block.
        u32 i;  // Declare the local or global variable i.
        for(i=0;i<(ms/10);i++)  // Iterate using the initialization, loop condition, and update expression.
        {  // Begin the function or control-structure block.
                delay_ms(10);  // Call delay_ms() to perform the named operation.
                if(emergency_flag)  // Evaluate the condition before executing the following statement or block.
                        return 1;  // Return 1 to the caller.
                if(watchEdit&&rtc_edit_flag)  // Evaluate the condition before executing the following statement or block.
                        return 1;  // Return 1 to the caller.
        }  // End the current function or control-structure block.
        return 0;  // Return 0 to the caller.
}  // End the current function or control-structure block.

