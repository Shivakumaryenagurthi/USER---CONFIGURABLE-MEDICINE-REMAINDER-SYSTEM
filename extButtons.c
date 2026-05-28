/* extButtons.c
 * Configures two external interrupt lines via the VIC.
 *
 * BTN0 (EINT0 / P0.1) — dose-acknowledge button.
 *   ISR: immediately silences the buzzer and sets ackFlag = 1.
 *
 * BTN1 (EINT1 / P0.3) — settings / edit button.
 *   ISR: sets editFlag = 1; main loop opens settings on next pass.
 */
#include "type.h"
#include "pinConfig.h"
#include <lpc21xx.h>
#include "extButtons.h"

extern volatile u32 ackFlag;
extern volatile u32 editFlag;

void SetupButtons()
{
        /* --- BTN0 : EINT0 on P0.1 --- */
        PINSEL0  = PINSEL0 & ~(3<<BTN0_BIT);
        PINSEL0 |= BTN0_PINSEL;
        VICIntEnable = 1<<BTN0_CH;
        VICVectCntl0 = (1<<5) | BTN0_CH;
        VICVectAddr0 = (u32)btn0_isr;

        /* --- BTN1 : EINT1 on P0.3 --- */
        PINSEL0  = PINSEL0 & ~(3<<BTN1_BIT);
        PINSEL0 |= BTN1_PINSEL;
        VICIntEnable = 1<<BTN1_CH;
        VICVectCntl1 = (1<<5) | BTN1_CH;
        VICVectAddr1 = (u32)btn1_isr;

        /* Buzzer pin as output */
        IODIR1 |= 1<<BZR_PIN;
}

/*
 * btn0_isr()
 * Fires instantly when the acknowledge button (EINT0) is pressed.
 * Cuts the buzzer and signals triggerAlarm() to show CONFIRMED.
 */
void btn0_isr(void) __irq
{
        IOCLR1      = 1<<BZR_PIN;      /* cut buzzer immediately      */
        ackFlag     = 1;               /* signal: dose acknowledged   */
        EXTINT      = 1<<0;            /* clear EINT0 pending flag    */
        VICVectAddr = 0;               /* signal end of IRQ to VIC    */
}

/*
 * btn1_isr()
 * Fires instantly when the settings button (EINT1) is pressed.
 * The main loop checks editFlag each iteration and opens the menu.
 */
void btn1_isr(void) __irq
{
        editFlag    = 1;               /* signal: open settings menu  */
        EXTINT      = 1<<2;            /* clear EINT1 pending flag    */
        VICVectAddr = 0;               /* signal end of IRQ to VIC    */
}
