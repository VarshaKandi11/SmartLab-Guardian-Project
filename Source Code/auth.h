//auth.h
#ifndef AUTH_H  // Start the include guard so this header is processed only once.
#define AUTH_H  // Define AUTH_H for use in the project.
#include "types.h"  // Include types.h declarations and definitions.

//Auth_Verify() results
#define AUTH_SUCCESS  0     //correct password
#define AUTH_FAIL     1     //3 wrong tries -> lockout time was served
#define AUTH_ABORT    2     //emergency / RTC edit switch interrupted

//Auth_ReadPassword() results
#define PWD_ENTERED   0     //full password typed and ENTER pressed
#define PWD_EVENT     1     //interrupted by emergency / RTC edit switch

u8   Auth_ReadPassword(s8 *buf,u8 showTries);  // Declare the Auth_ReadPassword() function prototype for calls from other code.
u8   Auth_Compare(s8 *buf);  // Declare the Auth_Compare() function prototype for calls from other code.
u8   Auth_Verify(cs8 *prompt);  // Declare the Auth_Verify() function prototype for calls from other code.
u8   Auth_IsLoggedIn(void);  // Declare the Auth_IsLoggedIn() function prototype for calls from other code.
void Auth_SetLoggedIn(u8 state);  // Declare the Auth_SetLoggedIn() function prototype for calls from other code.

#endif  // End the conditional-compilation section.


