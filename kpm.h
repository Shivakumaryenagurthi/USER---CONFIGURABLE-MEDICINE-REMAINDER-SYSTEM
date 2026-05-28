#ifndef KPM_H
#define KPM_H

#include "type.h"

void InitKPM(void);
u32  colScan(void);
u32  rowCheck(void);
u32  colCheck(void);
u32  keyScan(void);
u32  ReadNUM(void);
u32  ReadNUMWithDisp(u32 *k);

#endif
