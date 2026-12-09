//ui.h
#ifndef UI_H  // Start the include guard so this header is processed only once.
#define UI_H  // Define UI_H for use in the project.
#include "types.h"  // Include types.h declarations and definitions.

//which screen is on the LCD (decides what is refreshed automatically)
#define SCREEN_NONE     0  // Define SCREEN_NONE for use in the project.
#define SCREEN_LOGIN    1   //password screen          (no auto refresh)
#define SCREEN_ACTIVE   2   //devices + clock           (auto refresh)
#define SCREEN_OTHER    3   //static message screen     (no auto refresh)
#define SCREEN_CLOCK    4   //date/time screen          (auto refresh)

//---- basic helpers ----
void UI_SetScreen(u8 screen);  // Declare the UI_SetScreen() function prototype for calls from other code.
void UI_Goto(u8 lcdAddr);  // Declare the UI_Goto() function prototype for calls from other code.
void UI_Put(cs8 *s);  // Declare the UI_Put() function prototype for calls from other code.
void UI_Line(u8 lineAddr,cs8 *text);  // Declare the UI_Line() function prototype for calls from other code.
void UI_ShowMsg(cs8 *text);  // Declare the UI_ShowMsg() function prototype for calls from other code.

//---- screens ----
void UI_Splash(void);  // Declare the UI_Splash() function prototype for calls from other code.
void UI_ShowTimeScreen(u32 ms);  // Declare the UI_ShowTimeScreen() function prototype for calls from other code.
void UI_ShowLogin(cs8 *prompt,u8 triesLeft);  // Declare the UI_ShowLogin() function prototype for calls from other code.
void UI_ShowTries(u8 triesLeft);  // Declare the UI_ShowTries() function prototype for calls from other code.
void UI_ShowWrong(u8 triesLeft);  // Declare the UI_ShowWrong() function prototype for calls from other code.
void UI_ShowTooShort(void);  // Declare the UI_ShowTooShort() function prototype for calls from other code.
void UI_ShowLocked(u8 secLeft);  // Declare the UI_ShowLocked() function prototype for calls from other code.
void UI_ShowGranted(void);  // Declare the UI_ShowGranted() function prototype for calls from other code.
void UI_ShowDenied(void);  // Declare the UI_ShowDenied() function prototype for calls from other code.
void UI_ShowOpenHours(void);  // Declare the UI_ShowOpenHours() function prototype for calls from other code.
void UI_ShowActive(void);  // Declare the UI_ShowActive() function prototype for calls from other code.
void UI_ShowLabClosed(void);  // Declare the UI_ShowLabClosed() function prototype for calls from other code.
void UI_ShowEmergency(void);  // Declare the UI_ShowEmergency() function prototype for calls from other code.
void UI_ShowEmergencyHeader(void);  // Declare the UI_ShowEmergencyHeader() function prototype for calls from other code.
void UI_PwdShow(u8 count);  // Declare the UI_PwdShow() function prototype for calls from other code.

//---- input / timing with event handling ----
u8   UI_PollKey(void);  // Declare the UI_PollKey() function prototype for calls from other code.
u8   UI_WaitKey(void);  // Declare the UI_WaitKey() function prototype for calls from other code.
u8   UI_DelayEvt(u32 ms,u8 watchEdit);  // Declare the UI_DelayEvt() function prototype for calls from other code.

#endif  // End the conditional-compilation section.
