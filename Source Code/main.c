//main.c
//--------------------------------------------------------------------
// SMARTLAB GUARDIAN : Secure and Automated Laboratory Control System
// Target : LPC2148 (Vector ARM7 development board), Keil uVision
//
// System states
//   ST_LOGIN     : password prompt (3 tries)
//   ST_ACTIVE    : access granted, devices controlled by keypad / IR remote
//   ST_EMERGENCY : emergency switch pressed, everything OFF, password reset
//
// Interrupts (flags set in ISR, handled here)
//   EINT0 (P0.1) emergency switch   -> emergency_flag
//   EINT1 (P0.3) RTC edit switch    -> rtc_edit_flag
//--------------------------------------------------------------------
#include <LPC21xx.h>  // Include LPC21xx.h declarations and definitions.
#include "types.h"  // Include types.h declarations and definitions.
#include "defines.h"  // Include defines.h declarations and definitions.
#include "config.h"  // Include config.h declarations and definitions.
#include "delay.h"  // Include delay.h declarations and definitions.
#include "system.h"  // Include system.h declarations and definitions.
#include "lcd.h"  // Include lcd.h declarations and definitions.
#include "lcd_defines.h"  // Include lcd_defines.h declarations and definitions.
#include "kpm.h"  // Include kpm.h declarations and definitions.
#include "rtc.h"  // Include rtc.h declarations and definitions.
#include "ir.h"  // Include ir.h declarations and definitions.
#include "device.h"  // Include device.h declarations and definitions.
#include "buzzer.h"  // Include buzzer.h declarations and definitions.
#include "interrupt.h"  // Include interrupt.h declarations and definitions.
#include "scheduler.h"  // Include scheduler.h declarations and definitions.
#include "auth.h"  // Include auth.h declarations and definitions.
#include "ui.h"  // Include ui.h declarations and definitions.
#include "rtc_editor.h"  // Include rtc_editor.h declarations and definitions.

//system states
#define ST_LOGIN      0  // Define ST_LOGIN for use in the project.
#define ST_ACTIVE     1  // Define ST_ACTIVE for use in the project.
#define ST_EMERGENCY  2  // Define ST_EMERGENCY for use in the project.

//------------------------------------------------------------------
// RTC edit request : password needed unless user is already logged in
// (password check ignores lab hours, so a wrong clock can be fixed)
//------------------------------------------------------------------
static void Do_RTCEdit(void)  // Authorize and run the RTC date/time editing workflow.
{  // Begin the function or control-structure block.
        u8 ok;  // Declare the local or global variable ok.
        ok=1;  // Assign the calculated or selected value to ok.
        if(!Auth_IsLoggedIn())  // Evaluate the condition before executing the following statement or block.
                ok=(Auth_Verify("EDIT PWD:")==AUTH_SUCCESS)?1:0;  // Assign the calculated or selected value to ok.

        if(ok && !emergency_flag)  // Evaluate the condition before executing the following statement or block.
                RTCEdit_Run();  // Run the RTC editor and process the selected date/time changes.

        //Debounce the physical RTC-edit switch outside the ISR before accepting another request.
        if(!emergency_latched)  // Evaluate the condition before executing the following statement or block.
        {  // Begin the function or control-structure block.
                delay_ms(200);  // Call delay_ms() to perform the named operation.
                Int_EnableRTCEdit();  // Call Int_EnableRTCEdit() to perform the named operation.
        }  // End the current function or control-structure block.
}  // End the current function or control-structure block.

//------------------------------------------------------------------
// STATE 1 : LOGIN
//------------------------------------------------------------------
static u8 State_Login(void)  // Run the password authentication and lab-hours access state.
{  // Begin the function or control-structure block.
        u8 rc;  // Declare the local or global variable rc.

        Auth_SetLoggedIn(0);  // Call Auth_SetLoggedIn() to perform the named operation.
        if(emergency_flag)  // Evaluate the condition before executing the following statement or block.
                return ST_EMERGENCY;  // Return ST_EMERGENCY to the caller.

        rc=Auth_Verify("ENTER PWD:");  // Assign the calculated or selected value to rc.

        //---- interrupted by a switch ----
        if(rc==AUTH_ABORT)  // Evaluate the condition before executing the following statement or block.
        {  // Begin the function or control-structure block.
                if(emergency_flag)  // Evaluate the condition before executing the following statement or block.
                        return ST_EMERGENCY;  // Return ST_EMERGENCY to the caller.
                if(rtc_edit_flag)  // Evaluate the condition before executing the following statement or block.
                {  // Begin the function or control-structure block.
                        rtc_edit_flag=0;  // Assign the calculated or selected value to rtc_edit_flag.
                        Do_RTCEdit();  // Call Do_RTCEdit() to perform the named operation.
                        if(emergency_flag)  // Evaluate the condition before executing the following statement or block.
                                return ST_EMERGENCY;  // Return ST_EMERGENCY to the caller.
                }  // End the current function or control-structure block.
                return ST_LOGIN;  // Return ST_LOGIN to the caller.
        }  // End the current function or control-structure block.

        //---- 3 wrong tries : lockout time already served ----
        if(rc==AUTH_FAIL)  // Evaluate the condition before executing the following statement or block.
                return ST_LOGIN;  // Return ST_LOGIN to the caller.

        //---- correct password : check the lab operating hours ----
        if(!Sched_IsOpenNow())  // Evaluate the condition before executing the following statement or block.
        {  // Begin the function or control-structure block.
                UI_ShowDenied();  // Call UI_ShowDenied() to perform the named operation.
                Buzzer_BeepN(2,200);  // Call Buzzer_BeepN() to perform the named operation.
                if(UI_DelayEvt(1500,0))  // Evaluate the condition before executing the following statement or block.
                        return ST_EMERGENCY;  // Return ST_EMERGENCY to the caller.
                UI_ShowOpenHours();  // Call UI_ShowOpenHours() to perform the named operation.
                if(UI_DelayEvt(2000,0))  // Evaluate the condition before executing the following statement or block.
                        return ST_EMERGENCY;  // Return ST_EMERGENCY to the caller.
                return ST_LOGIN;  // Return ST_LOGIN to the caller.
        }  // End the current function or control-structure block.

        UI_ShowGranted();  // Call UI_ShowGranted() to perform the named operation.
        Auth_SetLoggedIn(1);  // Call Auth_SetLoggedIn() to perform the named operation.
        Buzzer_Beep(100);  // Call Buzzer_Beep() to perform the named operation.
        if(UI_DelayEvt(1500,0))  // Evaluate the condition before executing the following statement or block.
                return ST_EMERGENCY;  // Return ST_EMERGENCY to the caller.
        return ST_ACTIVE;  // Return ST_ACTIVE to the caller.
}  // End the current function or control-structure block.

//------------------------------------------------------------------
// STATE 2 : ACTIVE (access granted)
//------------------------------------------------------------------
static u8 State_Active(void)  // Run the authenticated state and monitor user input, remote commands, and lab hours.
{  // Begin the function or control-structure block.
        u8 key;  // Declare the local or global variable key.

        Auth_SetLoggedIn(1);  // Call Auth_SetLoggedIn() to perform the named operation.
        UI_ShowActive();  // Call UI_ShowActive() to perform the named operation.

        while(1)  // Repeat the following statement or block while the condition is true.
        {  // Begin the function or control-structure block.
                //UI_PollKey also refreshes clock/device status and decodes IR
                key=UI_PollKey();  // Assign the calculated or selected value to key.

                //emergency has the highest priority
                if(emergency_flag)  // Evaluate the condition before executing the following statement or block.
                        return ST_EMERGENCY;  // Return ST_EMERGENCY to the caller.

                //RTC edit : devices stay as they are, screen is redrawn after
                if(rtc_edit_flag)  // Evaluate the condition before executing the following statement or block.
                {  // Begin the function or control-structure block.
                        rtc_edit_flag=0;  // Assign the calculated or selected value to rtc_edit_flag.
                        Do_RTCEdit();  // Call Do_RTCEdit() to perform the named operation.
                        if(emergency_flag)  // Evaluate the condition before executing the following statement or block.
                                return ST_EMERGENCY;  // Return ST_EMERGENCY to the caller.
                        return ST_ACTIVE;  // Return ST_ACTIVE to the caller.
                }  // End the current function or control-structure block.

                //lab hours over -> switch everything OFF and lock
                if(!Sched_IsOpenNow())  // Evaluate the condition before executing the following statement or block.
                {  // Begin the function or control-structure block.
                        Dev_AllOff();  // Set all controlled device outputs to OFF.
                        Auth_SetLoggedIn(0);  // Call Auth_SetLoggedIn() to perform the named operation.
                        UI_ShowLabClosed();  // Call UI_ShowLabClosed() to perform the named operation.
                        Buzzer_BeepN(3,200);  // Call Buzzer_BeepN() to perform the named operation.
                        if(UI_DelayEvt(3000,0))  // Evaluate the condition before executing the following statement or block.
                                return ST_EMERGENCY;  // Return ST_EMERGENCY to the caller.
                        return ST_LOGIN;  // Return ST_LOGIN to the caller.
                }  // End the current function or control-structure block.

                                //keypad command (devices are controlled only by the TV remote)
                if(key==KEY_LOGOUT)  // Evaluate the condition before executing the following statement or block.
                {  // Begin the function or control-structure block.
                        Dev_AllOff();  // Set all controlled device outputs to OFF.
                        Auth_SetLoggedIn(0);  // Call Auth_SetLoggedIn() to perform the named operation.
                        return ST_LOGIN;  // Return ST_LOGIN to the caller.
                }  // End the current function or control-structure block.
        }  // End the current function or control-structure block.
}  // End the current function or control-structure block.

//------------------------------------------------------------------
// STATE 3 : EMERGENCY
// Devices were already switched OFF and buzzer started inside the ISR.
// The system stays here (keypad, remote and switches are ignored).
// Press the RESET button of the kit to start again.
//------------------------------------------------------------------
static u8 State_Emergency(void)  // Keep the emergency state latched with devices OFF until hardware reset.
{  // Begin the function or control-structure block.
        //request is being handled now (latch stays 1 : devices cannot go ON)
        emergency_flag=0;  // Assign the calculated or selected value to emergency_flag.
        rtc_edit_flag=0;  // Assign the calculated or selected value to rtc_edit_flag.
        Auth_SetLoggedIn(0);  // Call Auth_SetLoggedIn() to perform the named operation.
        Dev_AllOff();               //make sure again
        Buzzer_On();                //buzzer ON
        UI_ShowEmergency();  // Display the emergency shutdown message.

        while(emergency_latched)  // Repeat the following statement or block while the condition is true.
        {  // Begin the function or control-structure block.
            IOSET1=(1<<DEV1_PIN)|(1<<DEV2_PIN);  // Drive the selected Port 1 output pins HIGH.
                //ignore every other switch press, keep devices OFF, buzzer ON
                emergency_flag=0;  // Assign the calculated or selected value to emergency_flag.
                rtc_edit_flag=0;  // Assign the calculated or selected value to rtc_edit_flag.
                //Dev_AllOff();^M
                //IOCLR1=(1<<DEV1_PIN)|(1<<DEV2_PIN);^M
                //IODIR1&=(1<<DEV1_PIN)|(1<<DEV2_PIN);^M

                Buzzer_On();  // Activate the buzzer output.
        }  // End the current function or control-structure block.
        return ST_EMERGENCY;  // Return ST_EMERGENCY to the caller.
}  // End the current function or control-structure block.

//------------------------------------------------------------------
// MAIN
//------------------------------------------------------------------
int main(void)  // Application entry point; initializes peripherals and runs the system state machine.
{  // Begin the function or control-structure block.
        u8 state;  // Declare the local or global variable state.

        //---- hardware initialisation (order matters) ----
        InitSystem();       //PLL, PCLK
        InitDevices();      //both devices OFF  (safe start)
        InitBuzzer();       //buzzer OFF
        InitLCD();  // Initialize the LCD interface.
        InitKPM();  // Initialize the keypad GPIO interface.
        IR_Init();  // Configure the infrared receiver input.
        RTC_Init();  // Initialize the real-time clock.
        Int_Init();         //enable emergency + RTC edit interrupts

        //---- start-up screens ----
        UI_Splash();            //SMART LAB GUARDIAN
        UI_ShowTimeScreen(3000);//current date and time

        //---- state machine ----
        state=ST_LOGIN;  // Assign the calculated or selected value to state.
        while(1)  // Repeat the following statement or block while the condition is true.
        {  // Begin the function or control-structure block.
                switch(state)  // Select a case according to the expression value.
                {  // Begin the function or control-structure block.
                        case ST_LOGIN:      state=State_Login();     break;  // Select this switch-case branch for the matching value.
                        case ST_ACTIVE:     state=State_Active();    break;  // Select this switch-case branch for the matching value.
                        case ST_EMERGENCY:  state=State_Emergency(); break;  // Select this switch-case branch for the matching value.
                        default:            state=ST_LOGIN;          break;  // Handle values not matched by the other switch cases.
                }  // End the current function or control-structure block.
        }  // End the current function or control-structure block.
}  // End the current function or control-structure block.

