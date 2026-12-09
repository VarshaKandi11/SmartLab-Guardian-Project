//interrupt.h
#ifndef INTERRUPT_H  // Start the include guard so this header is processed only once.
#define INTERRUPT_H  // Define INTERRUPT_H for use in the project.
#include "types.h"  // Include types.h declarations and definitions.

//set by ISR, cleared by main loop when the request is handled
extern volatile u32 emergency_flag;     //emergency switch pressed (new request)
extern volatile u32 rtc_edit_flag;      //RTC edit switch pressed  (new request)
//stays 1 from emergency press until password reset (blocks devices & beeps)
extern volatile u32 emergency_latched;  // Declare the local or global variable emergency_latched.

void Int_Init(void);  // Declare the Int_Init() function prototype for calls from other code.
void Int_EnableRTCEdit(void);  // Declare the Int_EnableRTCEdit() function prototype for calls from other code.

#endif  // End the conditional-compilation section.
