//rtc.h
#ifndef RTC_H  // Start the include guard so this header is processed only once.
#define RTC_H  // Define RTC_H for use in the project.
#include "types.h"  // Include types.h declarations and definitions.

enum days{SUN,MON,TUE,WED,THU,FRI,SAT};  // Execute this statement as part of the current operation.

void RTC_Init(void);  // Declare the RTC_Init() function prototype for calls from other code.
u8   RTC_IsValid(void);  // Declare the RTC_IsValid() function prototype for calls from other code.

void GetRTCTimeInfo(s32 *,s32 *,s32 *);  // Declare the GetRTCTimeInfo() function prototype for calls from other code.
void GetRTCDateInfo(s32 *,s32 *,s32 *);  // Declare the GetRTCDateInfo() function prototype for calls from other code.
void GetRTCDay(s32 *);  // Declare the GetRTCDay() function prototype for calls from other code.

void SetRTCTimeInfo(u32,u32,u32);  // Declare the SetRTCTimeInfo() function prototype for calls from other code.
void SetRTCDateInfo(u32,u32,u32);  // Declare the SetRTCDateInfo() function prototype for calls from other code.
void SetRTCDay(u32);  // Declare the SetRTCDay() function prototype for calls from other code.

u32  RTC_DayOfWeek(u32 date,u32 month,u32 year);  // Declare the RTC_DayOfWeek() function prototype for calls from other code.
u32  RTC_DaysInMonth(u32 month,u32 year);  // Declare the RTC_DaysInMonth() function prototype for calls from other code.
u8   RTC_IsDateTimeValid(u32 h,u32 m,u32 s,u32 d,u32 mo,u32 y);  // Declare the RTC_IsDateTimeValid() function prototype for calls from other code.
void RTC_SetDateTime(u32 h,u32 m,u32 s,u32 d,u32 mo,u32 y);  // Declare the RTC_SetDateTime() function prototype for calls from other code.

#endif  // End the conditional-compilation section.
