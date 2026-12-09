//delay.c
//Software (loop based) delays, calibrated for CCLK = 60MHz
#include "types.h"  // Include types.h declarations and definitions.
#include "delay.h"  // Include delay.h declarations and definitions.

void delay_us(u32 dlyUS)  // Define the delay_us() function and its implementation.
{  // Begin the function or control-structure block.
        //N * ~1us  @CCLK=60MHz
        for(dlyUS*=12;dlyUS>0;dlyUS--);  // Iterate using the initialization, loop condition, and update expression.
}  // End the current function or control-structure block.

void delay_ms(u32 dlyMS)  // Define the delay_ms() function and its implementation.
{  // Begin the function or control-structure block.
        //N * ~1ms  @CCLK=60MHz
        for(dlyMS*=12000;dlyMS>0;dlyMS--);  // Iterate using the initialization, loop condition, and update expression.
}  // End the current function or control-structure block.

void delay_s(u32 dlyS)  // Define the delay_s() function and its implementation.
{  // Begin the function or control-structure block.
        //N * ~1s @CCLK=60MHz
        for(dlyS*=12000000;dlyS>0;dlyS--);  // Iterate using the initialization, loop condition, and update expression.
}  // End the current function or control-structure block.
