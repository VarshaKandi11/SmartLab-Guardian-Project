//delay.h
#ifndef DELAY_H  // Start the include guard so this header is processed only once.
#define DELAY_H  // Define DELAY_H for use in the project.
#include "types.h"  // Include types.h declarations and definitions.

void delay_us(u32 dlyUS);  // Declare the delay_us() function prototype for calls from other code.
void delay_ms(u32 dlyMS);  // Declare the delay_ms() function prototype for calls from other code.
void delay_s(u32 dlyS);  // Declare the delay_s() function prototype for calls from other code.

#endif  // End the conditional-compilation section.
