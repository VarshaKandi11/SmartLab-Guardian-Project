//rtc_editor.h
#ifndef RTC_EDITOR_H  // Start the include guard so this header is processed only once.
#define RTC_EDITOR_H  // Define RTC_EDITOR_H for use in the project.
#include "types.h"  // Include types.h declarations and definitions.

#define EDIT_SAVED   0      //new time/date written to RTC
#define EDIT_CANCEL  1      //user pressed cancel key
#define EDIT_ABORT   2      //emergency came, nothing saved

u8 RTCEdit_Run(void);  // Declare the RTCEdit_Run() function prototype for calls from other code.

#endif  // End the conditional-compilation section.

