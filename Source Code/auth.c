//auth.c
//Keypad password authentication with limited tries
#include <LPC21xx.h>  // Include LPC21xx.h declarations and definitions.
#include "types.h"  // Include types.h declarations and definitions.
#include "config.h"  // Include config.h declarations and definitions.
#include "delay.h"  // Include delay.h declarations and definitions.
#include "lcd.h"  // Include lcd.h declarations and definitions.
#include "lcd_defines.h"  // Include lcd_defines.h declarations and definitions.
#include "interrupt.h"  // Include interrupt.h declarations and definitions.
#include "buzzer.h"  // Include buzzer.h declarations and definitions.
#include "ui.h"  // Include ui.h declarations and definitions.
#include "auth.h"  // Include auth.h declarations and definitions.

static volatile u8 g_loggedIn=0;          //1 = user authenticated
static u8 s_triesLeft=MAX_TRIES;          //kept between calls (no bypass)

u8 Auth_IsLoggedIn(void)  // Define the Auth_IsLoggedIn() function and its implementation.
{  // Begin the function or control-structure block.
        return g_loggedIn;  // Return g_loggedIn to the caller.
}  // End the current function or control-structure block.

void Auth_SetLoggedIn(u8 state)  // Define the Auth_SetLoggedIn() function and its implementation.
{  // Begin the function or control-structure block.
        g_loggedIn=state;  // Assign the calculated or selected value to g_loggedIn.
}  // End the current function or control-structure block.

//compare typed digits with PWD_STRING. returns 1 if match
u8 Auth_Compare(s8 *buf)  // Define the Auth_Compare() function and its implementation.
{  // Begin the function or control-structure block.
        cs8 *pwd;  // Declare the local or global variable pwd.
        u8 i;  // Declare the local or global variable i.
        pwd=PWD_STRING;  // Assign the calculated or selected value to pwd.
        for(i=0;i<PWD_LEN;i++)  // Iterate using the initialization, loop condition, and update expression.
        {  // Begin the function or control-structure block.
                if(buf[i]!=pwd[i])  // Evaluate the condition before executing the following statement or block.
                        return 0;  // Return 0 to the caller.
        }  // End the current function or control-structure block.
        return 1;  // Return 1 to the caller.
}  // End the current function or control-structure block.

/*
Read the password from keypad.
 digits    : stored in buf (shown as '*' on LCD)
 KEY_BACK  : delete last digit
 KEY_ENTER : accept (only when all PWD_LEN digits typed)
 extra digits beyond PWD_LEN are ignored
showTries : 1 -> restore "TRIES LEFT" line after a message
returns PWD_ENTERED or PWD_EVENT (emergency/RTC edit switch pressed)
*/
u8 Auth_ReadPassword(s8 *buf,u8 showTries)  // Define the Auth_ReadPassword() function and its implementation.
{  // Begin the function or control-structure block.
        u8 key,i;  // Declare the local or global variable i.
        i=0;  // Assign the calculated or selected value to i.
        CmdLCD(DSP_ON_CUR_ON);          //show cursor
        UI_PwdShow(i);  // Call UI_PwdShow() to perform the named operation.

        while(1)  // Repeat the following statement or block while the condition is true.
        {  // Begin the function or control-structure block.
                key=UI_WaitKey();  // Assign the calculated or selected value to key.

                //interrupted by a switch
                if(key==KEY_NONE)  // Evaluate the condition before executing the following statement or block.
                {  // Begin the function or control-structure block.
                        CmdLCD(DSP_ON_CUR_OFF);  // Call CmdLCD() to perform the named operation.
                        return PWD_EVENT;  // Return PWD_EVENT to the caller.
                }  // End the current function or control-structure block.

                if((key>='0')&&(key<='9'))  // Evaluate the condition before executing the following statement or block.
                {  // Begin the function or control-structure block.
                        if(i<PWD_LEN)  // Evaluate the condition before executing the following statement or block.
                        {  // Begin the function or control-structure block.
                                buf[i]=key;  // Assign the calculated or selected value to buf[i].
                                i++;  // Increment or decrement the state or loop counter by one.
                                UI_PwdShow(i);  // Call UI_PwdShow() to perform the named operation.
                        }  // End the current function or control-structure block.
                }  // End the current function or control-structure block.
                else if(key==KEY_BACK)  // Evaluate this condition when the preceding condition was false.
                {  // Begin the function or control-structure block.
                        if(i>0)  // Evaluate the condition before executing the following statement or block.
                        {  // Begin the function or control-structure block.
                                i--;  // Increment or decrement the state or loop counter by one.
                                UI_PwdShow(i);  // Call UI_PwdShow() to perform the named operation.
                        }  // End the current function or control-structure block.
                }  // End the current function or control-structure block.
                else if(key==KEY_ENTER)  // Evaluate this condition when the preceding condition was false.
                {  // Begin the function or control-structure block.
                        if(i==PWD_LEN)  // Evaluate the condition before executing the following statement or block.
                        {  // Begin the function or control-structure block.
                                buf[i]=0;  // Assign the calculated or selected value to buf[i].
                                CmdLCD(DSP_ON_CUR_OFF);  // Call CmdLCD() to perform the named operation.
                                return PWD_ENTERED;  // Return PWD_ENTERED to the caller.
                        }  // End the current function or control-structure block.
                        //password too short
                        UI_ShowTooShort();  // Call UI_ShowTooShort() to perform the named operation.
                        if(UI_DelayEvt(1000,1))  // Evaluate the condition before executing the following statement or block.
                        {  // Begin the function or control-structure block.
                                CmdLCD(DSP_ON_CUR_OFF);  // Call CmdLCD() to perform the named operation.
                                return PWD_EVENT;  // Return PWD_EVENT to the caller.
                        }  // End the current function or control-structure block.
                        if(showTries)  // Evaluate the condition before executing the following statement or block.
                                UI_ShowTries(s_triesLeft);  // Call UI_ShowTries() to perform the named operation.
                        else  // Execute this alternative when the preceding condition was false.
                                UI_ShowEmergencyHeader();  // Call UI_ShowEmergencyHeader() to perform the named operation.
                        UI_PwdShow(i);  // Call UI_PwdShow() to perform the named operation.
                }  // End the current function or control-structure block.
                //all other keys are ignored
        }  // End the current function or control-structure block.
}  // End the current function or control-structure block.

//lockout after MAX_TRIES wrong passwords. returns 1 if emergency came
static u8 Auth_Lockout(void)  // Define the Auth_Lockout() function and its implementation.
{  // Begin the function or control-structure block.
        u8 s;  // Declare the local or global variable s.
        Buzzer_BeepN(3,150);  // Call Buzzer_BeepN() to perform the named operation.
        for(s=LOCKOUT_SEC;s>0;s--)  // Iterate using the initialization, loop condition, and update expression.
        {  // Begin the function or control-structure block.
                UI_ShowLocked(s);  // Call UI_ShowLocked() to perform the named operation.
                //only emergency may interrupt the lockout
                if(UI_DelayEvt(1000,0))  // Evaluate the condition before executing the following statement or block.
                        return 1;  // Return 1 to the caller.
        }  // End the current function or control-structure block.
        //switch pressed during lockout must not skip it
        rtc_edit_flag=0;  // Assign the calculated or selected value to rtc_edit_flag.
        return 0;  // Return 0 to the caller.
}  // End the current function or control-structure block.

/*
Ask for password with MAX_TRIES attempts.
prompt : text shown on line 3 (e.g. "ENTER PWD:")
returns AUTH_SUCCESS, AUTH_FAIL (locked out) or AUTH_ABORT (switch)
*/
u8 Auth_Verify(cs8 *prompt)  // Define the Auth_Verify() function and its implementation.
{  // Begin the function or control-structure block.
        s8 buf[PWD_LEN+1];  // Declare the local or global variable buf.
        u8 rc;  // Declare the local or global variable rc.

        while(1)  // Repeat the following statement or block while the condition is true.
        {  // Begin the function or control-structure block.
                //no tries left -> lock the keypad for LOCKOUT_SEC seconds
                if(s_triesLeft==0)  // Evaluate the condition before executing the following statement or block.
                {  // Begin the function or control-structure block.
                        rc=Auth_Lockout();  // Assign the calculated or selected value to rc.
                        if(rc)  // Evaluate the condition before executing the following statement or block.
                                return AUTH_ABORT;  // Return AUTH_ABORT to the caller.
                        s_triesLeft=MAX_TRIES;  // Assign the calculated or selected value to s_triesLeft.
                        return AUTH_FAIL;  // Return AUTH_FAIL to the caller.
                }  // End the current function or control-structure block.

                UI_ShowLogin(prompt,s_triesLeft);  // Call UI_ShowLogin() to perform the named operation.
                rc=Auth_ReadPassword(buf,1);  // Assign the calculated or selected value to rc.
                if(rc==PWD_EVENT)  // Evaluate the condition before executing the following statement or block.
                        return AUTH_ABORT;  // Return AUTH_ABORT to the caller.

                if(Auth_Compare(buf))  // Evaluate the condition before executing the following statement or block.
                {  // Begin the function or control-structure block.
                        s_triesLeft=MAX_TRIES;  // Assign the calculated or selected value to s_triesLeft.
                        return AUTH_SUCCESS;  // Return AUTH_SUCCESS to the caller.
                }  // End the current function or control-structure block.

                //wrong password
                s_triesLeft--;  // Increment or decrement the state or loop counter by one.
                if(s_triesLeft>0)  // Evaluate the condition before executing the following statement or block.
                {  // Begin the function or control-structure block.
                        UI_ShowWrong(s_triesLeft);      //"WRONG! 2 TRY LEFT"
                        Buzzer_Beep(200);  // Call Buzzer_Beep() to perform the named operation.
                        if(UI_DelayEvt(1500,1))  // Evaluate the condition before executing the following statement or block.
                                return AUTH_ABORT;  // Return AUTH_ABORT to the caller.
                }  // End the current function or control-structure block.
        }  // End the current function or control-structure block.
}  // End the current function or control-structure block.
