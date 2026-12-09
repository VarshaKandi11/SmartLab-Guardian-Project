//config.h
//--------------------------------------------------------------------
// SmartLab Guardian : PROJECT CONFIGURATION (all tunable settings)
// Change pins / password / lab hours / IR codes ONLY in this file.
//--------------------------------------------------------------------
#ifndef CONFIG_H  // Start the include guard so this header is processed only once.
#define CONFIG_H  // Define CONFIG_H for use in the project.

//------------------------- CLOCK ------------------------------------
#define FOSC  12000000          //crystal frequency (12MHz)
#define CCLK  (FOSC*5)          //cpu clock  = 60MHz (PLL M=5)
#define PCLK  (CCLK/4)          //peripheral clock = 15MHz (VPBDIV=0)

//------------------------- PIN MAP ----------------------------------
//LCD   : P0.8-P0.15 (data), P0.16 RS, P0.17 RW, P0.18 EN  (lcd_defines.h)
//KEYPAD: P1.16-P1.19 rows, P1.20-P1.23 cols               (kpm_defines.h)
//EINT0 : P0.1  -> emergency switch                        (interrupt_defines.h)
//EINT1 : P0.3  -> RTC edit switch                         (interrupt_defines.h)
//NOTE  : connect the kit jumper wires to match the pins below
#define IR_PIN              4   //P0.4 <- TSOP1738 OUT pin
#define BUZZER_PIN          5   //P0.5 -> buzzer
#define DEV1_PIN            28 //P1.24 -> LED1 (Device 1)
#define DEV2_PIN            29  //P1.25 -> LED2 (Device 2)

#define DEV_ACTIVE_LOW      0 //1: LED glows with logic 1 (LED1-LED4 on kit)
                                //0: LED glows with logic 0 (LED5-LED8 on kit)
#define BUZZER_ACTIVE_HIGH  1   //1: buzzer sounds with logic 1

//------------------------- SECURITY ---------------------------------
#define PWD_LEN             4           //number of password digits
#define PWD_STRING          "1234"      //lab password (digits only)
#define MAX_TRIES           3           //wrong attempts allowed
#define LOCKOUT_SEC         10          //lock time after MAX_TRIES wrong

//------------------------- LCD --------------------------------------
//LCD is 16 columns x 2 lines (JHD 162A). All screens are made for it.

//------------------------- LAB OPERATING HOURS ----------------------
//access allowed when  OPEN <= time < CLOSE   (24hr format)
#define LAB_OPEN_HOUR       9  // Define LAB_OPEN_HOUR for use in the project.
#define LAB_OPEN_MIN        0  // Define LAB_OPEN_MIN for use in the project.
#define LAB_CLOSE_HOUR      17  // Define LAB_CLOSE_HOUR for use in the project.
#define LAB_CLOSE_MIN       0  // Define LAB_CLOSE_MIN for use in the project.

//------------------------- RTC --------------------------------------
#define RTC_USE_EXT_XTAL    0   //0: derive 32.768kHz from PCLK (PREINT/PREFRAC)
                                //1: use external 32.768kHz crystal on RTCX1/X2
//default date/time loaded when RTC has no valid time (after power on)
#define RTC_FORCE_DEFAULT   0   //1: ALWAYS load the default time below at every
                                //   reset (use for ONE download to fix a wrong
                                //   time, then set back to 0)
                                //0: keep the time the RTC already holds
#define DEF_HOUR            12  // Define DEF_HOUR for use in the project.
#define DEF_MIN             43  // Define DEF_MIN for use in the project.
#define DEF_SEC             0  // Define DEF_SEC for use in the project.
#define DEF_DATE            20  // Define DEF_DATE for use in the project.
#define DEF_MONTH           11  // Define DEF_MONTH for use in the project.
#define DEF_YEAR            2026  // Define DEF_YEAR for use in the project.

//------------------------- INTERRUPT / KEY TIMING -------------------
#define KEY_DEBOUNCE_MS     20      //keypad debounce time

//------------------------- IR REMOTE (RC5 protocol) -----------------
#define IR_ENABLE           1   //set 0 if TSOP1738 is not connected
#define IR_ACCEPT_ANY_ADDR  1   //1: accept any remote address
#define IR_SYS_ADDR         0   //RC5 system address (0 = TV) if above is 0
#define IR_CMD_DEV1         1   //RC5 command for remote key '1' -> toggle D1
#define IR_CMD_DEV2         2   //RC5 command for remote key '2' -> toggle D2

//------------------------- KEYPAD KEY ROLES -------------------------
 //(the characters must exist in kpmLUT of kpm.c : digits 0-9 and A,B,C,D)
#define KEY_NONE             0     //no key / event happened
#define KEY_ENTER           'D'   //confirm / save
#define KEY_BACK            'C'   //backspace / cancel / exit
#define KEY_LEFT            'A'   //cursor back  (RTC edit)
#define KEY_RIGHT           'B'   //cursor forward (RTC edit)
#define KEY_LOGOUT          'C'   //logout (in access mode)
#define KEY_DEV1            '1'   //toggle device 1 from keypad
#define KEY_DEV2            '2'   //toggle device 2 from keypad

#endif  // End the conditional-compilation section.
