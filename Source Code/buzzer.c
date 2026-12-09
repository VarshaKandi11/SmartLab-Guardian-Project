//buzzer.c
#include <LPC21xx.h>  // Include LPC21xx.h declarations and definitions.
#include "types.h"  // Include types.h declarations and definitions.
#include "defines.h"  // Include defines.h declarations and definitions.
#include "config.h"  // Include config.h declarations and definitions.
#include "delay.h"  // Include delay.h declarations and definitions.
#include "interrupt.h"  // Include interrupt.h declarations and definitions.
#include "buzzer.h"  // Include buzzer.h declarations and definitions.

void InitBuzzer(void)  // Define the InitBuzzer() function and its implementation.
{  // Begin the function or control-structure block.
        IODIR0|=(1U<<BUZZER_PIN);  // Set the selected bits in IODIR0 while preserving all other bits.
        Buzzer_Off();  // Call Buzzer_Off() to perform the named operation.
}  // End the current function or control-structure block.

void Buzzer_On(void)  // Define the Buzzer_On() function and its implementation.
{  // Begin the function or control-structure block.
#if BUZZER_ACTIVE_HIGH  // Compile this section only when the stated condition is true.
        IOSET0=1U<<BUZZER_PIN;  // Drive the selected Port 0 output pins HIGH.
#else  // Select the alternative compile-time branch.
        IOCLR0=1U<<BUZZER_PIN;  // Drive the selected Port 0 output pins LOW.
#endif  // End the conditional-compilation section.
}  // End the current function or control-structure block.

void Buzzer_Off(void)  // Define the Buzzer_Off() function and its implementation.
{  // Begin the function or control-structure block.
#if BUZZER_ACTIVE_HIGH  // Compile this section only when the stated condition is true.
        IOCLR0=1U<<BUZZER_PIN;  // Drive the selected Port 0 output pins LOW.
#else  // Select the alternative compile-time branch.
        IOSET0=1U<<BUZZER_PIN;  // Drive the selected Port 0 output pins HIGH.
#endif  // End the conditional-compilation section.
}  // End the current function or control-structure block.

//single beep of 'ms' milliseconds (does nothing during emergency)
void Buzzer_Beep(u32 ms)  // Define the Buzzer_Beep() function and its implementation.
{  // Begin the function or control-structure block.
        if(emergency_latched)  // Evaluate the condition before executing the following statement or block.
                return;  // Return control to the caller.
        Buzzer_On();  // Activate the buzzer output.
        delay_ms(ms);  // Call delay_ms() to perform the named operation.
        //do not silence the alarm if emergency came during the beep
        if(!emergency_latched)  // Evaluate the condition before executing the following statement or block.
                Buzzer_Off();  // Call Buzzer_Off() to perform the named operation.
}  // End the current function or control-structure block.

//n beeps, each 'ms' ON and 'ms' OFF
void Buzzer_BeepN(u8 n,u32 ms)  // Define the Buzzer_BeepN() function and its implementation.
{  // Begin the function or control-structure block.
        u8 i;  // Declare the local or global variable i.
        for(i=0;i<n;i++)  // Iterate using the initialization, loop condition, and update expression.
        {  // Begin the function or control-structure block.
                Buzzer_Beep(ms);  // Call Buzzer_Beep() to perform the named operation.
                delay_ms(ms);  // Call delay_ms() to perform the named operation.
        }  // End the current function or control-structure block.
}  // End the current function or control-structure block.
