//ir.c
//TSOP1738 IR receiver + RC5 (Philips) remote decoding.
//Decoding logic is the working IR code (RC5_Receive with delay_us polling):
//  - the line is idle HIGH, an IR burst pulls it LOW
//  - the first falling edge is the middle of start bit S1
//  - every bit has a transition in its middle, we re-synchronise on that
//    edge, wait 1/4 bit and sample :  LOW = '1',  HIGH = '0'
//  - if the emergency / RTC edit interrupt is pending, decoding is given
//    up at once
//
//RC5 frame (14 bits, 1 bit = 1.778ms):
//   S1 S2 T A4 A3 A2 A1 A0 C5 C4 C3 C2 C1 C0
//   S1,S2 = start bits (1), T = toggle bit (flips on every NEW key press)
//   A = 5 bit system address, C = 6 bit command
#include <LPC21xx.h>  // Include LPC21xx.h declarations and definitions.
#include "types.h"  // Include types.h declarations and definitions.
#include "defines.h"  // Include defines.h declarations and definitions.
#include "config.h"  // Include config.h declarations and definitions.
#include "delay.h"  // Include delay.h declarations and definitions.
#include "interrupt.h"  // Include interrupt.h declarations and definitions.
#include "ir.h"  // Include ir.h declarations and definitions.

#define RC5_T_US            1778    //one bit time
#define RC5_H_US            889     //half bit time
#define RC5_Q_US            444     //quarter bit time
#define RC5_STEP_US         20      //polling step while waiting for an edge
#define RC5_IDLE_US         4000    //line HIGH for this long = frame over
#define RC5_IDLE_MAX_US     10000   //give up waiting for idle (10ms)

//last accepted key (duplicate frame filter : a held key repeats its frame)
static u8 lastAddr=0;  // Assign the calculated or selected value to static u8 lastAddr.
static u8 lastCmd=0;  // Assign the calculated or selected value to static u8 lastCmd.
static u8 lastToggle=0;  // Assign the calculated or selected value to static u8 lastToggle.
static u8 prevKeyValid=0;           //1 once a key has been stored

void IR_Init(void)  // Configure the TSOP1738 input pin as a GPIO input.
{  // Begin the function or control-structure block.
        //IR pin as GPIO input (TSOP1738 OUT is idle HIGH)
#if IR_PIN<16  // Compile this section only when the stated condition is true.
        PINSEL0&=~(3U<<(IR_PIN*2));  // Clear the selected bits in PINSEL0 while preserving all other bits.
#else  // Select the alternative compile-time branch.
        PINSEL1&=~(3U<<((IR_PIN-16)*2));  // Clear the selected bits in PINSEL1 while preserving all other bits.
#endif  // End the conditional-compilation section.
        IODIR0&=~(1U<<IR_PIN);  // Clear the selected bits in IODIR0 while preserving all other bits.
}  // End the current function or control-structure block.

//returns 1 when line goes LOW (a remote frame has started)
u8 IR_Detect(void)  // Check whether the active-low IR receiver line indicates a frame.
{  // Begin the function or control-structure block.
#if IR_ENABLE  // Compile this section only when the stated condition is true.
        return (READBIT(IOPIN0,IR_PIN)==0)?1:0;  // Return (READBIT(IOPIN0,IR_PIN)==0)?1:0 to the caller.
#else  // Select the alternative compile-time branch.
        return 0;  // Return 0 to the caller.
#endif  // End the conditional-compilation section.
}  // End the current function or control-structure block.

//returns 1 if the emergency or RTC edit switch interrupt is waiting
static u8 IR_InterruptPending(void)  // Define the IR_InterruptPending() function and its implementation.
{  // Begin the function or control-structure block.
        if(emergency_flag||rtc_edit_flag)  // Evaluate the condition before executing the following statement or block.
                return 1;  // Return 1 to the caller.
        return 0;  // Return 0 to the caller.
}  // End the current function or control-structure block.

//returns 1 if the remote address is accepted
static u8 IR_AddressOk(u8 sys)  // Define the IR_AddressOk() function and its implementation.
{  // Begin the function or control-structure block.
#if IR_ACCEPT_ANY_ADDR  // Compile this section only when the stated condition is true.
        return 1;  // Return 1 to the caller.
#else  // Select the alternative compile-time branch.
        return (sys==IR_SYS_ADDR)?1:0;  // Return (sys==IR_SYS_ADDR)?1:0 to the caller.
#endif  // End the conditional-compilation section.
}  // End the current function or control-structure block.

//wait until the line changes from 'lvl'.
//returns 1 if the edge came within maxUs, else 0
static u8 IR_WaitEdge(u8 lvl,u32 maxUs)  // Define the IR_WaitEdge() function and its implementation.
{  // Begin the function or control-structure block.
        u32 t;  // Declare the local or global variable t.
        t=0;  // Assign the calculated or selected value to t.
        while(t<maxUs)  // Repeat the following statement or block while the condition is true.
        {  // Begin the function or control-structure block.
                if(IR_InterruptPending())  // Evaluate the condition before executing the following statement or block.
                        return 0;  // Return 0 to the caller.
                if(READBIT(IOPIN0,IR_PIN)!=lvl)  // Evaluate the condition before executing the following statement or block.
                        return 1;  // Return 1 to the caller.
                delay_us(RC5_STEP_US);  // Call delay_us() to perform the named operation.
                t+=RC5_STEP_US;  // Add the right-hand value to t.
        }  // End the current function or control-structure block.
        return 0;  // Return 0 to the caller.
}  // End the current function or control-structure block.

//wait until the line stays HIGH for 4ms (frame is over)
static void IR_WaitIdle(void)  // Define the IR_WaitIdle() function and its implementation.
{  // Begin the function or control-structure block.
        u32 t,idle;  // Declare the local or global variable idle.
        t=0;  // Assign the calculated or selected value to t.
        idle=0;  // Assign the calculated or selected value to idle.
        while(t<RC5_IDLE_MAX_US)  // Repeat the following statement or block while the condition is true.
        {  // Begin the function or control-structure block.
                if(IR_InterruptPending())  // Evaluate the condition before executing the following statement or block.
                        return;  // Return control to the caller.
                //line low (IR burst still present) -> restart idle measurement
                if(READBIT(IOPIN0,IR_PIN)==0)  // Evaluate the condition before executing the following statement or block.
                        idle=0;  // Assign the calculated or selected value to idle.
                else  // Execute this alternative when the preceding condition was false.
                        idle+=RC5_STEP_US;  // Add the right-hand value to idle.
                if(idle>=RC5_IDLE_US)  // Evaluate the condition before executing the following statement or block.
                        return;  // Return control to the caller.
                delay_us(RC5_STEP_US);  // Call delay_us() to perform the named operation.
                t+=RC5_STEP_US;  // Add the right-hand value to t.
        }  // End the current function or control-structure block.
}  // End the current function or control-structure block.

/*
Receive the 13 bits after the first falling edge (middle of S1).
sys : 5 bit system address,  c : 6 bit command,  tog : toggle bit
returns 1 if a valid frame was received, else 0
*/
static u8 IR_Receive(u8 *sys,u8 *c,u8 *tog)  // Define the IR_Receive() function and its implementation.
{  // Begin the function or control-structure block.
        u32 data,i;  // Declare the local or global variable i.
        u8 lvl;  // Declare the local or global variable lvl.

        data=1;                             //start bit S1 = 1

        //from the middle of S1 to 3/4 of the next bit (first half of S2)
        delay_us(RC5_T_US-RC5_Q_US);  // Call delay_us() to perform the named operation.

        for(i=0;i<13;i++)                   //S2,T,A4..A0,C5..C0
        {  // Begin the function or control-structure block.
                if(IR_InterruptPending())  // Evaluate the condition before executing the following statement or block.
                        return 0;  // Return 0 to the caller.

                //level in the first half of this bit
                lvl=READBIT(IOPIN0,IR_PIN);  // Assign the calculated or selected value to lvl.

                //wait for the transition in the middle of the bit (re-sync)
                if(!IR_WaitEdge(lvl,RC5_T_US))  // Evaluate the condition before executing the following statement or block.
                        return 0;  // Return 0 to the caller.

                if(IR_InterruptPending())  // Evaluate the condition before executing the following statement or block.
                        return 0;  // Return 0 to the caller.

                //1/4 bit after the edge : middle of the second half, sample
                delay_us(RC5_Q_US);  // Call delay_us() to perform the named operation.
                if(READBIT(IOPIN0,IR_PIN)==0)  // Evaluate the condition before executing the following statement or block.
                        data=(data<<1)|1;           //LOW  = 1 (TSOP output is inverted)
                else  // Execute this alternative when the preceding condition was false.
                        data=(data<<1);             //HIGH = 0

                //half a bit later : middle of the first half of the next bit
                delay_us(RC5_H_US);  // Call delay_us() to perform the named operation.
        }  // End the current function or control-structure block.

        //2nd start bit must be 1
        if(((data>>12)&1)!=1)  // Evaluate the condition before executing the following statement or block.
                return 0;  // Return 0 to the caller.

        *tog=(data>>11)&1;                  //toggle bit
        *sys=(data>>6)&0x1F;                //system address
        *c  = data&0x3F;                    //command
        return 1;  // Return 1 to the caller.
}  // End the current function or control-structure block.

/*
Decode one RC5 frame. Call when IR_Detect() returned 1.
cmd : pointer to store 6 bit command
returns 1 : new valid command (not an auto repeat of a held key)
        0 : noise / wrong address / repeat of same key press
*/
u8 IR_GetCommand(u8 *cmd)  // Decode and validate one RC5 frame and return a new remote command.
{  // Begin the function or control-structure block.
        u8 sys,c,tog;  // Declare the local or global variable tog.
        u8 result;  // Declare the local or global variable result.

        result=0;  // Assign the calculated or selected value to result.

        //do not decode if a switch interrupt is pending
        if(IR_InterruptPending())  // Evaluate the condition before executing the following statement or block.
                return 0;  // Return 0 to the caller.

        if(IR_Receive(&sys,&c,&tog))  // Evaluate the condition before executing the following statement or block.
        {  // Begin the function or control-structure block.
                if(IR_InterruptPending())  // Evaluate the condition before executing the following statement or block.
                        return 0;  // Return 0 to the caller.

                if(IR_AddressOk(sys))  // Evaluate the condition before executing the following statement or block.
                {  // Begin the function or control-structure block.
                        //same address + command + toggle = held key (auto repeat)
                        if(!(prevKeyValid&&(sys==lastAddr)&&  // Evaluate the condition before executing the following statement or block.
                             (c==lastCmd)&&(tog==lastToggle)))  // Continue the current declaration or expression.
                        {  // Begin the function or control-structure block.
                                lastAddr=sys;  // Assign the calculated or selected value to lastAddr.
                                lastCmd=c;  // Assign the calculated or selected value to lastCmd.
                                lastToggle=tog;  // Assign the calculated or selected value to lastToggle.
                                prevKeyValid=1;  // Assign the calculated or selected value to prevKeyValid.

                                *cmd=c;
                                result=1;  // Assign the calculated or selected value to result.
                        }  // End the current function or control-structure block.
                }  // End the current function or control-structure block.
        }  // End the current function or control-structure block.

        //wait until the line is idle so the same frame is not decoded twice
        IR_WaitIdle();  // Call IR_WaitIdle() to perform the named operation.

        return result;  // Return result to the caller.
}  // End the current function or control-structure block.
