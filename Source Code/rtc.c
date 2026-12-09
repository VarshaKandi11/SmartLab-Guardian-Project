//rtc.c
//On-chip Real Time Clock of LPC2148
#include <LPC21xx.h>  // Include LPC21xx.h declarations and definitions.
#include "types.h"  // Include types.h declarations and definitions.
#include "defines.h"  // Include defines.h declarations and definitions.
#include "config.h"  // Include config.h declarations and definitions.
#include "rtc.h"  // Include rtc.h declarations and definitions.

//RTC prescaler values to get 32.768kHz from PCLK
// PREINT  = int(PCLK/32768) - 1
// PREFRAC = PCLK - ((PREINT+1) * 32768)
//(for PCLK=15MHz  ->  PREINT=456, PREFRAC=25024)
#define PREINT_VAL   ((PCLK/32768)-1)  // Define PREINT_VAL for use in the project.
#define PREFRAC_VAL  (PCLK-((PREINT_VAL+1)*32768))  // Define PREFRAC_VAL for use in the project.

//RTC Clock Control Register (CCR) bits
#define RTC_ENABLE   (1<<0)   //1 = RTC counters enabled
#define RTC_RESET    (1<<1)   //1 = reset counters
#define RTC_CLKSRC   (1<<4)   //1 = external 32.768kHz crystal (LPC2148 only)

//------------------------------------------------------------------
//returns 1 if RTC is running and holds a sensible date/time
u8 RTC_IsValid(void)  // Define the RTC_IsValid() function and its implementation.
{  // Begin the function or control-structure block.
        if(!(CCR&RTC_ENABLE))  // Evaluate the condition before executing the following statement or block.
                return 0;  // Return 0 to the caller.
        if(HOUR>23 || MIN>59 || SEC>59)  // Evaluate the condition before executing the following statement or block.
                return 0;  // Return 0 to the caller.
        if(MONTH<1 || MONTH>12 || DOM<1 || DOM>31)  // Evaluate the condition before executing the following statement or block.
                return 0;  // Return 0 to the caller.
        if(YEAR<2000 || YEAR>2099)  // Evaluate the condition before executing the following statement or block.
                return 0;  // Return 0 to the caller.
        return 1;  // Return 1 to the caller.
}  // End the current function or control-structure block.

/*
Initialize the RTC.
If the RTC already runs with a valid time (e.g. after a reset button
press) the time is kept, otherwise default time/date from config.h
are loaded. With RTC_FORCE_DEFAULT=1 the default is always loaded.
*/
void RTC_Init(void)  // Initialize the RTC clock source and preserve or load the configured date/time.
{  // Begin the function or control-structure block.
   u8 keep;  // Declare the local or global variable keep.
   u32 h, m, s, d, mo, y, dw;  // Declare the local or global variable dw.
   keep=0;  // Assign the calculated or selected value to keep.
   h=m=s=d=mo=y=dw=0;  // Assign the calculated or selected value to h.
#if !RTC_FORCE_DEFAULT  // Compile this section only when the stated condition is true.
        //keep the running time (battery backed RTC / reset button)
        if(RTC_IsValid())  // Evaluate the condition before executing the following statement or block.
        {  // Begin the function or control-structure block.
        keep=1;  // Assign the calculated or selected value to keep.
        h=HOUR; m=MIN; s=SEC; d=DOM; mo=MONTH; y=YEAR; dw=DOW;  // Assign the calculated or selected value to h.
        }  // End the current function or control-structure block.
#endif  // End the conditional-compilation section.

        //Always stop the rtc and select the clock source again
        CCR=RTC_RESET;  // Control RTC reset, enable, and clock-source selection.

#if RTC_USE_EXT_XTAL  // Compile this section only when the stated condition is true.
        //use external 32.768kHz crystal as RTC clock
        CCR=RTC_ENABLE|RTC_CLKSRC;  // Control RTC reset, enable, and clock-source selection.
#else  // Select the alternative compile-time branch.
        //derive 32.768kHz from PCLK using the prescaler
        PREINT=PREINT_VAL;  // Load the RTC prescaler integer value for the selected RTC clock source.
        PREFRAC=PREFRAC_VAL;  // Load the RTC prescaler fractional value for the selected RTC clock source.
        CCR=RTC_ENABLE;  // Control RTC reset, enable, and clock-source selection.
#endif  // End the conditional-compilation section.
        if(keep)  // Evaluate the condition before executing the following statement or block.
        {  // Begin the function or control-structure block.
           SetRTCTimeInfo(h,m,s);  // Call SetRTCTimeInfo() to perform the named operation.
           SetRTCDateInfo(d,mo,y);  // Call SetRTCDateInfo() to perform the named operation.
           SetRTCDay(dw);  // Call SetRTCDay() to perform the named operation.
        }  // End the current function or control-structure block.
        else  // Execute this alternative when the preceding condition was false.
        {  // Begin the function or control-structure block.
          //load default time and date
          SetRTCTimeInfo(DEF_HOUR,DEF_MIN,DEF_SEC);  // Call SetRTCTimeInfo() to perform the named operation.
          SetRTCDateInfo(DEF_DATE,DEF_MONTH,DEF_YEAR);  // Call SetRTCDateInfo() to perform the named operation.
          SetRTCDay(RTC_DayOfWeek(DEF_DATE,DEF_MONTH,DEF_YEAR));  // Call SetRTCDay() to perform the named operation.
        }  // End the current function or control-structure block.
}  // End the current function or control-structure block.

/*
Get the current RTC time
hour/minute/second : pointers to store the values
(read again if the seconds changed while reading -> no wrong value
 at the moment of roll over)
*/
void GetRTCTimeInfo(s32 *hour,s32 *minute,s32 *second)  // Define the GetRTCTimeInfo() function and its implementation.
{  // Begin the function or control-structure block.
        do  // Begin a loop whose condition is evaluated after the block executes.
        {  // Begin the function or control-structure block.
                *second=SEC;
                *minute=MIN;
                *hour=HOUR;
        }while(*second!=(s32)SEC);  // Execute this statement as part of the current operation.
}  // End the current function or control-structure block.

//Get the current RTC date (date 1-31, month 1-12, year 4 digits)
void GetRTCDateInfo(s32 *date,s32 *month,s32 *year)  // Define the GetRTCDateInfo() function and its implementation.
{  // Begin the function or control-structure block.
        *date=DOM;
        *month=MONTH;
        *year=YEAR;
}  // End the current function or control-structure block.

//Get day of week (0=SUN ... 6=SAT)
void GetRTCDay(s32 *day)  // Define the GetRTCDay() function and its implementation.
{  // Begin the function or control-structure block.
        *day=DOW;
}  // End the current function or control-structure block.

//Set the RTC time
void SetRTCTimeInfo(u32 hour,u32 minute,u32 second)  // Define the SetRTCTimeInfo() function and its implementation.
{  // Begin the function or control-structure block.
        HOUR=hour;  // Write the hour field of the RTC.
        MIN=minute;  // Write the minute field of the RTC.
        SEC=second;  // Write the seconds field of the RTC.
}  // End the current function or control-structure block.

//Set the RTC date
void SetRTCDateInfo(u32 date,u32 month,u32 year)  // Define the SetRTCDateInfo() function and its implementation.
{  // Begin the function or control-structure block.
        DOM=date;  // Write the day-of-month field of the RTC.
        MONTH=month;  // Write the month field of the RTC.
        YEAR=year;  // Write the year field of the RTC.
}  // End the current function or control-structure block.

//Set the day of week (0=SUN ... 6=SAT)
void SetRTCDay(u32 day)  // Define the SetRTCDay() function and its implementation.
{  // Begin the function or control-structure block.
        DOW=day;  // Write the day-of-week field of the RTC.
}  // End the current function or control-structure block.

//returns 1 if year is a leap year
static u8 RTC_IsLeap(u32 year)  // Define the RTC_IsLeap() function and its implementation.
{  // Begin the function or control-structure block.
        if((year%400)==0)  // Evaluate the condition before executing the following statement or block.
                return 1;  // Return 1 to the caller.
        if((year%100)==0)  // Evaluate the condition before executing the following statement or block.
                return 0;  // Return 0 to the caller.
        return ((year%4)==0)?1:0;  // Return ((year%4)==0)?1:0 to the caller.
}  // End the current function or control-structure block.

//number of days in the given month (1-12)
u32 RTC_DaysInMonth(u32 month,u32 year)  // Define the RTC_DaysInMonth() function and its implementation.
{  // Begin the function or control-structure block.
        static const u8 dim[12]={31,28,31,30,31,30,31,31,30,31,30,31};  // Assign the calculated or selected value to static const u8 dim[12].
        if(month<1 || month>12)  // Evaluate the condition before executing the following statement or block.
                return 0;  // Return 0 to the caller.
        if(month==2 && RTC_IsLeap(year))  // Evaluate the condition before executing the following statement or block.
                return 29;  // Return 29 to the caller.
        return dim[month-1];  // Return dim[month-1] to the caller.
}  // End the current function or control-structure block.

//day of week from date (0=SUN ... 6=SAT) - Sakamoto's method
u32 RTC_DayOfWeek(u32 date,u32 month,u32 year)  // Define the RTC_DayOfWeek() function and its implementation.
{  // Begin the function or control-structure block.
        static const u8 t[12]={0,3,2,5,0,3,5,1,4,6,2,4};  // Assign the calculated or selected value to static const u8 t[12].
        if(month<3)  // Evaluate the condition before executing the following statement or block.
                year-=1;  // Subtract the right-hand value from year.
        return (year+(year/4)-(year/100)+(year/400)+t[month-1]+date)%7;  // Return (year+(year/4)-(year/100)+(year/400)+t[month-1]+date)%7 to the caller.
}  // End the current function or control-structure block.

//returns 1 if all given values form a legal date and time
u8 RTC_IsDateTimeValid(u32 h,u32 m,u32 s,u32 d,u32 mo,u32 y)  // Define the RTC_IsDateTimeValid() function and its implementation.
{  // Begin the function or control-structure block.
        if(h>23 || m>59 || s>59)  // Evaluate the condition before executing the following statement or block.
                return 0;  // Return 0 to the caller.
        if(y<2000 || y>2099)  // Evaluate the condition before executing the following statement or block.
                return 0;  // Return 0 to the caller.
        if(mo<1 || mo>12)  // Evaluate the condition before executing the following statement or block.
                return 0;  // Return 0 to the caller.
        if(d<1 || d>RTC_DaysInMonth(mo,y))  // Evaluate the condition before executing the following statement or block.
                return 0;  // Return 0 to the caller.
        return 1;  // Return 1 to the caller.
}  // End the current function or control-structure block.

//stop the clock, write new date/time (day of week is calculated), restart
void RTC_SetDateTime(u32 h,u32 m,u32 s,u32 d,u32 mo,u32 y)  // Define the RTC_SetDateTime() function and its implementation.
{  // Begin the function or control-structure block.
        CCR&=~RTC_ENABLE;  // Control RTC reset, enable, and clock-source selection.
        SetRTCTimeInfo(h,m,s);  // Call SetRTCTimeInfo() to perform the named operation.
        SetRTCDateInfo(d,mo,y);  // Call SetRTCDateInfo() to perform the named operation.
        SetRTCDay(RTC_DayOfWeek(d,mo,y));  // Call SetRTCDay() to perform the named operation.
        CCR|=RTC_ENABLE;  // Control RTC reset, enable, and clock-source selection.
}  // End the current function or control-structure block.

