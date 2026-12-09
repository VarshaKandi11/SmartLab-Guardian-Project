//interrupt.c
//External interrupts:
//  EINT0 (P0.1) -> emergency shutdown
//  EINT1 (P0.3) -> RTC edit request
#include <LPC21xx.h>  // Include LPC21xx.h declarations and definitions.
#include "types.h"  // Include types.h declarations and definitions.
#include "defines.h"  // Include defines.h declarations and definitions.
#include "config.h"  // Include config.h declarations and definitions.
#include "device.h"  // Include device.h declarations and definitions.
#include "buzzer.h"  // Include buzzer.h declarations and definitions.
#include "interrupt_defines.h"  // Include interrupt_defines.h declarations and definitions.
#include "interrupt.h"  // Include interrupt.h declarations and definitions.

volatile u32 emergency_flag   = 0;  // Assign the calculated or selected value to volatile u32 emergency_flag.
volatile u32 rtc_edit_flag    = 0;  // Assign the calculated or selected value to volatile u32 rtc_edit_flag.
volatile u32 emergency_latched= 0;  // Assign the calculated or selected value to volatile u32 emergency_latched.

void eint0_isr(void) __irq;  // Declare the eint0_isr() function prototype for calls from other code.
void eint1_isr(void) __irq;  // Declare the eint1_isr() function prototype for calls from other code.

void Int_Init(void)  // Configure the LPC2148 external interrupt pins and VIC vector slots.
{  // Begin the function or control-structure block.
        //P0.1 as EINT0
        PINSEL0&=~(3<<(EINT0_PIN*2));  // Clear the selected bits in PINSEL0 while preserving all other bits.
        PINSEL0|=EINT0_PIN_FUNC;  // Set the selected bits in PINSEL0 while preserving all other bits.

        //P0.3 as EINT1
        PINSEL0&=~(3<<(EINT1_PIN*2));  // Clear the selected bits in PINSEL0 while preserving all other bits.
        PINSEL0|=EINT1_PIN_FUNC;  // Set the selected bits in PINSEL0 while preserving all other bits.

        //edge sensitive, falling edge (switch press pulls line low)
        EXTMODE |=(1<<0)|(1<<1);  // Configure EINT0 and EINT1 for edge-sensitive triggering.
        EXTPOLAR&=~((1<<0)|(1<<1));  // Select falling-edge polarity for the external switch inputs.
        //clear any pending request
        EXTINT=(1<<0)|(1<<1);  // Clear the pending external-interrupt request by writing a one to its flag bit.

        //all as IRQ (not FIQ)
        VICIntSelect=0;  // Select IRQ rather than FIQ for the configured interrupt channels.

        //EINT0 -> vector slot 0 (highest priority = emergency)
        VICVectCntl0=(1<<5)|EINT0_VIC_CHNO;  // Enable VIC vector slot 0 and assign the EINT0 interrupt channel to it.
        VICVectAddr0=(unsigned)eint0_isr;  // Register the EINT0 interrupt service routine address in VIC vector slot 0.

        //EINT1 -> vector slot 1
        VICVectCntl1=(1<<5)|EINT1_VIC_CHNO;  // Enable VIC vector slot 1 and assign the EINT1 interrupt channel to it.
        VICVectAddr1=(unsigned)eint1_isr;  // Register the EINT1 interrupt service routine address in VIC vector slot 1.

        //enable both interrupts in VIC
        VICIntEnable=(1<<EINT0_VIC_CHNO)|(1<<EINT1_VIC_CHNO);  // Enable the selected interrupt channel in the VIC.
}  // End the current function or control-structure block.

//EMERGENCY ISR : acts immediately in hardware, main loop shows the screen
void eint0_isr(void) __irq  // Handle the emergency interrupt and immediately force the devices to the safe OFF state.
{  // Begin the function or control-structure block.
        // Disable further emergency interrupts; the emergency remains latched until hardware reset.
        VICIntEnClr=(1<<EINT0_VIC_CHNO);  // Disable the selected interrupt channel in the VIC.
        emergency_latched=1;  // Assign the calculated or selected value to emergency_latched.
        Dev_AllOff();  // Set all controlled device outputs to OFF.
        Buzzer_On();  // Activate the buzzer output.
        emergency_flag=1;  // Assign the calculated or selected value to emergency_flag.
        EXTINT=1<<0;  // Clear the pending external-interrupt request by writing a one to its flag bit.
        VICVectAddr=0;  // Acknowledge completion of the current VIC interrupt service routine.
}  // End the current function or control-structure block.

// RTC edit ISR: accept one request and mask EINT1 until the main loop finishes editing.
void eint1_isr(void) __irq  // Capture one RTC-edit request and mask further RTC-edit edges until the request is handled.
{  // Begin the function or control-structure block.
        VICIntEnClr=(1<<EINT1_VIC_CHNO);  // Disable the selected interrupt channel in the VIC.
        rtc_edit_flag=1;  // Assign the calculated or selected value to rtc_edit_flag.
        EXTINT=1<<1;  // Clear the pending external-interrupt request by writing a one to its flag bit.
        VICVectAddr=0;  // Acknowledge completion of the current VIC interrupt service routine.
}  // End the current function or control-structure block.

// Re-enable the RTC edit switch after the request has been handled and the switch has settled.
void Int_EnableRTCEdit(void)  // Re-enable the RTC-edit interrupt after the request has been handled.
{  // Begin the function or control-structure block.
        if(!emergency_latched)  // Evaluate the condition before executing the following statement or block.
                VICIntEnable=(1<<EINT1_VIC_CHNO);  // Enable the selected interrupt channel in the VIC.
}  // End the current function or control-structure block.
