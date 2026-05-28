#ifndef ALARMCONTROL_H
#define ALARMCONTROL_H

#include "type.h"

void checkDoseAlarm(s32 d1Mn, s32 d1Hr, s32 d1Sc,
                    s32 d2Mn, s32 d2Hr, s32 d2Sc,
                    s32 d3Mn, s32 d3Hr, s32 d3Sc,
                    s32 curHr, s32 curMn, s32 curSc);

void triggerAlarm(void);

void openSettings(s32 *d1Mn, s32 *d1Hr,
                  s32 *d2Mn, s32 *d2Hr,
                  s32 *d3Mn, s32 *d3Hr);

#endif
