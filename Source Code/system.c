//system.c
//Clock setup: CCLK = 60MHz (12MHz x 5), PCLK = CCLK/4 = 15MHz
#include <LPC21xx.h>  // Include LPC21xx.h declarations and definitions.
#include "types.h"  // Include types.h declarations and definitions.
#include "config.h"  // Include config.h declarations and definitions.
#include "system.h"  // Include system.h declarations and definitions.

void InitSystem(void)  // Define the InitSystem() function and its implementation.
{  // Begin the function or control-structure block.
        //PCLK = CCLK/4  (VPBDIV=0 is the reset default, set explicitly)
        VPBDIV=0x00;  // Set the peripheral clock divider to the configured CCLK-to-PCLK ratio.

        //if startup code has already connected the PLL, do nothing
        //(PLLSTAT bit8 = PLLC : PLL connected)
        if(!(PLLSTAT&(1<<8)))  // Evaluate the condition before executing the following statement or block.
        {  // Begin the function or control-structure block.
                //MSEL=4 (M=5), PSEL=1 (P=2)  => FCCO = 60MHz*2*2 = 240MHz
                PLLCFG=0x24;  // Configure the PLL multiplier and divider values.
                //enable PLL
                PLLCON=0x01;  // Enable or connect the processor PLL according to the assigned control bits.
                PLLFEED=0xAA;  // Apply the required PLL feed sequence to latch the PLL configuration.
                PLLFEED=0x55;  // Apply the required PLL feed sequence to latch the PLL configuration.
                //wait for PLL lock (PLLSTAT bit10 = PLOCK)
                while(!(PLLSTAT&(1<<10)));  // Repeat the following statement or block while the condition is true.
                //connect PLL
                PLLCON=0x03;  // Enable or connect the processor PLL according to the assigned control bits.
                PLLFEED=0xAA;  // Apply the required PLL feed sequence to latch the PLL configuration.
                PLLFEED=0x55;  // Apply the required PLL feed sequence to latch the PLL configuration.
        }  // End the current function or control-structure block.
}  // End the current function or control-structure block.
