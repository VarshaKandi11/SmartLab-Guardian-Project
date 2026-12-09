//buzzer.h
#ifndef BUZZER_H  // Start the include guard so this header is processed only once.
#define BUZZER_H  // Define BUZZER_H for use in the project.
#include "types.h"  // Include types.h declarations and definitions.

void InitBuzzer(void);  // Declare the InitBuzzer() function prototype for calls from other code.
void Buzzer_On(void);  // Declare the Buzzer_On() function prototype for calls from other code.
void Buzzer_Off(void);  // Declare the Buzzer_Off() function prototype for calls from other code.
void Buzzer_Beep(u32 ms);  // Declare the Buzzer_Beep() function prototype for calls from other code.
void Buzzer_BeepN(u8 n,u32 ms);  // Declare the Buzzer_BeepN() function prototype for calls from other code.

#endif  // End the conditional-compilation section.
