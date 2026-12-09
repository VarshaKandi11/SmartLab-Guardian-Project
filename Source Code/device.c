//device.c
//Two laboratory devices (configured as two LEDs on port1)
#include <LPC21xx.h>  // Include LPC21xx.h declarations and definitions.
#include "types.h"  // Include types.h declarations and definitions.
#include "defines.h"  // Include defines.h declarations and definitions.
#include "config.h"  // Include config.h declarations and definitions.
#include "interrupt.h"  // Include interrupt.h declarations and definitions.
#include "device.h"  // Include device.h declarations and definitions.

static volatile u8 devState[2];      //1 = ON, 0 = OFF

//drive the physical pin according to active level
static void Dev_Drive(u8 id,u8 state)  // Define the Dev_Drive() function and its implementation.
{  // Begin the function or control-structure block.
        u32 mask;  // Declare the local or global variable mask.
        mask=(id==DEV1)?(1U<<DEV1_PIN):(1U<<DEV2_PIN);  // Assign the calculated or selected value to mask.
#if DEV_ACTIVE_LOW  // Compile this section only when the stated condition is true.
        if(state) IOCLR1=mask; else IOSET1=mask;  // Evaluate the condition before executing the following statement or block.
#else  // Select the alternative compile-time branch.
        if(state) IOSET1=mask; else IOCLR1=mask;  // Evaluate the condition before executing the following statement or block.
#endif  // End the conditional-compilation section.
        devState[id]=state;  // Assign the calculated or selected value to devState[id].
}  // End the current function or control-structure block.

void InitDevices(void)  // Define the InitDevices() function and its implementation.
{  // Begin the function or control-structure block.
        //device pins as output
        IODIR1|=(1U<<DEV1_PIN)|(1U<<DEV2_PIN);  // Set the selected bits in IODIR1 while preserving all other bits.
        //safe start-up state : both OFF
        Dev_AllOff();  // Set all controlled device outputs to OFF.
}  // End the current function or control-structure block.

void Dev_Set(u8 id,u8 state)  // Define the Dev_Set() function and its implementation.
{  // Begin the function or control-structure block.
        if(id>DEV2)  // Evaluate the condition before executing the following statement or block.
                return;  // Return control to the caller.
        //no device may be switched ON while emergency is active
        if(state && emergency_latched)  // Evaluate the condition before executing the following statement or block.
                return;  // Return control to the caller.
        Dev_Drive(id,state?1:0);  // Call Dev_Drive() to perform the named operation.
        //check emergency again after writing output^M
        if(state&& emergency_latched)  // Evaluate the condition before executing the following statement or block.
           Dev_Drive(id,0);  // Call Dev_Drive() to perform the named operation.
}  // End the current function or control-structure block.

void Dev_Toggle(u8 id)  // Invert the requested device state while respecting the emergency latch.
{  // Begin the function or control-structure block.
        if(id>DEV2)  // Evaluate the condition before executing the following statement or block.
                return;  // Return control to the caller.
        Dev_Set(id,devState[id]?0:1);  // Call Dev_Set() to perform the named operation.
}  // End the current function or control-structure block.

u8 Dev_Get(u8 id)  // Define the Dev_Get() function and its implementation.
{  // Begin the function or control-structure block.
        if(id>DEV2)  // Evaluate the condition before executing the following statement or block.
                return 0;  // Return 0 to the caller.
        return devState[id];  // Return devState[id] to the caller.
}  // End the current function or control-structure block.

void Dev_AllOff(void)  // Drive both device outputs to their configured OFF state.
{  // Begin the function or control-structure block.
        Dev_Drive(DEV1,0);  // Call Dev_Drive() to perform the named operation.
        Dev_Drive(DEV2,0);  // Call Dev_Drive() to perform the named operation.
}  // End the current function or control-structure block.

