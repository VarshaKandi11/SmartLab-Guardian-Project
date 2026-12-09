//ir.h
#ifndef IR_H  // Start the include guard so this header is processed only once.
#define IR_H  // Define IR_H for use in the project.
#include "types.h"  // Include types.h declarations and definitions.

void IR_Init(void);  // Declare the IR_Init() function prototype for calls from other code.
u8   IR_Detect(void);               //1 if a remote frame has started
u8   IR_GetCommand(u8 *cmd);        //1 if new valid command received

#endif  // End the conditional-compilation section.
