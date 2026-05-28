#ifndef RTC_H
#define RTC_H

#include "type.h"

void InitRTC(void);
void GetRTCTimeInfo(s32 *hour, s32 *min, s32 *sec);
void configureDateTime(void);
void SetRTCTimeInfo(s32  hour, s32  min, s32  sec);
void DisplayRTCTime(s32  hour, s32  min, s32  sec);
void GetRTCDateInfo(s32 *date, s32 *day, s32 *month, s32 *year);
void SetRTCDateInfo(s32  date, s32  day, s32  month, s32  year);
void DisplayRTCDate(s32  date, s32  day, s32  month, s32  year);
void RTC(void);

#endif
