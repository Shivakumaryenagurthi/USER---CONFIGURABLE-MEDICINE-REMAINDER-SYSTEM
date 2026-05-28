#ifndef DOSE_H
#define DOSE_H

#include "type.h"

void configureDoses(s32 *d1Mn, s32 *d1Hr,
                    s32 *d2Mn, s32 *d2Hr,
                    s32 *d3Mn, s32 *d3Hr);

void DoseMenu(s32 *d1Mn, s32 *d1Hr,
              s32 *d2Mn, s32 *d2Hr,
              s32 *d3Mn, s32 *d3Hr);

void EditDose1(s32 *d1Hr, s32 *d1Mn);
void EditDose2(s32 *d2Hr, s32 *d2Mn);
void EditDose3(s32 *d3Hr, s32 *d3Mn);

void setDoseHour(s32 *hr, s32 *mn, s32 slot);
void setDoseMin(s32  *hr, s32 *mn, s32 slot);
void showDoseTime(s32  hr, s32  mn, s32 slot);
void printDoseTime(s32  hr, s32  mn);

#endif
