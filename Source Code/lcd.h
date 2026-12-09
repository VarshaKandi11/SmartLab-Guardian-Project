//lcd.h
#ifndef LCD_H  // Start the include guard so this header is processed only once.
#define LCD_H  // Define LCD_H for use in the project.
#include "types.h"  // Include types.h declarations and definitions.

void WriteLCD(u8 byte);  // Declare the WriteLCD() function prototype for calls from other code.
void CmdLCD(u8 cmd);  // Declare the CmdLCD() function prototype for calls from other code.
void InitLCD(void);  // Declare the InitLCD() function prototype for calls from other code.
void CharLCD(u8 asciiVal);  // Declare the CharLCD() function prototype for calls from other code.
void StrLCD(s8 *);  // Declare the StrLCD() function prototype for calls from other code.
void U32LCD(u32);  // Declare the U32LCD() function prototype for calls from other code.
void S32LCD(s32);  // Declare the S32LCD() function prototype for calls from other code.
void F32LCD(f32,u8 nDP);  // Declare the F32LCD() function prototype for calls from other code.
void BuildCGRAM(const u8 *p,u8 nBytes);  // Declare the BuildCGRAM() function prototype for calls from other code.

#endif  // End the conditional-compilation section.
