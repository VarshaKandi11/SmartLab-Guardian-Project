//remote.c
//Supervisory control : TV remote toggles Device1 / Device2
#include <LPC21xx.h>  // Include LPC21xx.h declarations and definitions.
#include "types.h"  // Include types.h declarations and definitions.
#include "config.h"  // Include config.h declarations and definitions.
#include "interrupt.h"  // Include interrupt.h declarations and definitions.
#include "ir.h"  // Include ir.h declarations and definitions.
#include "device.h"  // Include device.h declarations and definitions.
#include "auth.h"  // Include auth.h declarations and definitions.
#include "remote.h"  // Include remote.h declarations and definitions.

//call when IR_Detect() is true
void Remote_Process(void)  // Define the Remote_Process() function and its implementation.
{  // Begin the function or control-structure block.
        u8 cmd;  // Declare the local or global variable cmd.

        //decode the frame (always, so the line is released)
        if(!IR_GetCommand(&cmd))  // Evaluate the condition before executing the following statement or block.
                return;  // Return control to the caller.

        //ignore remote if nobody is logged in or emergency is active
        if(emergency_latched || !Auth_IsLoggedIn())  // Evaluate the condition before executing the following statement or block.
                return;  // Return control to the caller.

        if(cmd==IR_CMD_DEV1)  // Evaluate the condition before executing the following statement or block.
                Dev_Toggle(DEV1);  // Call Dev_Toggle() to perform the named operation.
        else if(cmd==IR_CMD_DEV2)  // Evaluate this condition when the preceding condition was false.
                Dev_Toggle(DEV2);  // Call Dev_Toggle() to perform the named operation.
        //any other command is ignored
}  // End the current function or control-structure block.
