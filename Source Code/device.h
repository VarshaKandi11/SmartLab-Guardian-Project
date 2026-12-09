//device.h
#ifndef DEVICE_H  // Start the include guard so this header is processed only once.
#define DEVICE_H  // Define DEVICE_H for use in the project.
#include "types.h"  // Include types.h declarations and definitions.

#define DEV1  0     //Device 1 (LED1)
#define DEV2  1     //Device 2 (LED2)

void InitDevices(void);  // Declare the InitDevices() function prototype for calls from other code.
void Dev_Set(u8 id,u8 state);  // Declare the Dev_Set() function prototype for calls from other code.
void Dev_Toggle(u8 id);  // Declare the Dev_Toggle() function prototype for calls from other code.
u8   Dev_Get(u8 id);  // Declare the Dev_Get() function prototype for calls from other code.
void Dev_AllOff(void);  // Declare the Dev_AllOff() function prototype for calls from other code.

#endif  // End the conditional-compilation section.
