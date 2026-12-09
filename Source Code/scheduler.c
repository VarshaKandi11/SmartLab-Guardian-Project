//scheduler.c
//Time based access : lab can be used only inside operating hours
#include <LPC21xx.h>  // Include LPC21xx.h declarations and definitions.
#include "types.h"  // Include types.h declarations and definitions.
#include "config.h"  // Include config.h declarations and definitions.
#include "rtc.h"  // Include rtc.h declarations and definitions.
#include "scheduler.h"  // Include scheduler.h declarations and definitions.

//returns 1 if current RTC time is inside  OPEN <= now < CLOSE
u8 Sched_IsOpenNow(void)  // Define the Sched_IsOpenNow() function and its implementation.
{  // Begin the function or control-structure block.
        s32 h,m,s;  // Declare the local or global variable s.
        u32 now,open,close;  // Declare the local or global variable close.

        GetRTCTimeInfo(&h,&m,&s);  // Call GetRTCTimeInfo() to perform the named operation.
        //convert everything to "minutes since midnight"
        now  =(h*60)+m;  // Assign the calculated or selected value to now.
        open =(LAB_OPEN_HOUR*60)+LAB_OPEN_MIN;  // Assign the calculated or selected value to open.
        close=(LAB_CLOSE_HOUR*60)+LAB_CLOSE_MIN;  // Assign the calculated or selected value to close.

        return ((now>=open)&&(now<close))?1:0;  // Return ((now>=open)&&(now<close))?1:0 to the caller.
}  // End the current function or control-structure block.
