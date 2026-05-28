#ifndef EXTBUTTONS_H
#define EXTBUTTONS_H

#include "type.h"

void SetupButtons(void);        /* configure EINT0, EINT1 in VIC and buzzer pin */
void btn0_isr(void) __irq;      /* EINT0 ISR — dose acknowledged                */
void btn1_isr(void) __irq;      /* EINT1 ISR — open settings                    */

#endif
