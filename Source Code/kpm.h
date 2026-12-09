//kpm.h
#ifndef KPM_H  // Start the include guard so this header is processed only once.
#define KPM_H  // Define KPM_H for use in the project.
#include "types.h"  // Include types.h declarations and definitions.

void InitKPM(void);  // Declare the InitKPM() function prototype for calls from other code.
u8   ColScan(void);  // Declare the ColScan() function prototype for calls from other code.
u8   RowCheck(void);  // Declare the RowCheck() function prototype for calls from other code.
u8   ColCheck(void);  // Declare the ColCheck() function prototype for calls from other code.
u8   KeyScan(void);  // Declare the KeyScan() function prototype for calls from other code.
u32  ReadNum(void);  // Declare the ReadNum() function prototype for calls from other code.
void ReadNum2(u32 *,u8 *);  // Declare the ReadNum2() function prototype for calls from other code.

#endif  // End the conditional-compilation section.
