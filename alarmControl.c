/* alarmControl.c
 * Core alarm logic:
 *   checkDoseAlarm() - compares RTC time to all 3 dose times every second
 *   triggerAlarm()   - buzzes + animates LCD for up to 60s, handles ack
 *   openSettings()   - opens clock/dose edit menu when editFlag is set
 */
#include "type.h"
#include "lcd.h"
#include "kpm.h"
#include "alerts.h"
#include "alarmControl.h"
#include <lpc21xx.h>
#include "pinConfig.h"
#include "delay.h"
#include "rtc.h"
#include "dose.h"

extern volatile u32 ackFlag;
extern volatile u32 editFlag;

/*
 * Two custom 5x8 bell characters loaded into CGRAM slots 0 and 1.
 * Displayed alternately during the alarm animation on LCD line 2.
 *
 * Slot 0: bell swinging left    Slot 1: bell swinging right
 *  0x0E = 01110                  0x0E = 01110
 *  0x0E = 01110                  0x0E = 01110
 *  0x04 = 00100                  0x04 = 00100
 *  0x06 = 00110                  0x0C = 01100
 *  0x05 = 00101                  0x14 = 10100
 *  0x0C = 01100                  0x06 = 00110
 *  0x14 = 10100                  0x05 = 00101
 *  0x00 = 00000                  0x00 = 00000
 */
u8 bellPattern[16] = {
        0x0E,0x0E,0x04,0x06,0x05,0x0C,0x14,0x00,   /* bell char 0 */
        0x0E,0x0E,0x04,0x0C,0x14,0x06,0x05,0x00    /* bell char 1 */
};
u8 syringePattern[16] = {
    //0x04,0x04,0x0E,0x1F,0x0E,0x0E,0x04,0x0E,   /* char 0: syringe */
    //0x0E,0x1F,0x1B,0x1B,0x1F,0x0E,0x00,0x00    /* char 1: pill    */
		0x04,0x0E,0x1F,0x0E,0x04,0x04,0x00,0x00,   /* char 0: medical cross */
    0x00,0x0A,0x1F,0x1F,0x0E,0x04,0x00,0x00
};

/* ------------------------------------------------------------------ *
 *  checkDoseAlarm()
 *  Called every iteration of the main loop.
 *  Compares current RTC time (curHr:curMn:curSc) against all three
 *  stored dose times. Match is exact to the second.
 *  If matched and ackFlag is not already set, calls triggerAlarm().
 *  If no match this second, resets ackFlag to 0 so next alarm fires.
 * ------------------------------------------------------------------ */
void checkDoseAlarm(s32 d1Mn, s32 d1Hr, s32 d1Sc,
                    s32 d2Mn, s32 d2Hr, s32 d2Sc,
                    s32 d3Mn, s32 d3Hr, s32 d3Sc,
                    s32 curHr, s32 curMn, s32 curSc)
{
        if(d1Hr==curHr && d1Mn==curMn && d1Sc==curSc)
        {
                if(ackFlag) return;
                triggerAlarm();
                return;
        }
        if(d2Hr==curHr && d2Mn==curMn && d2Sc==curSc)
        {
                if(ackFlag) return;
                triggerAlarm();
                return;
        }
        if(d3Hr==curHr && d3Mn==curMn && d3Sc==curSc)
        {
                if(ackFlag) return;
                triggerAlarm();
                return;
        }
        ackFlag = 0;    /* no dose match this second — reset for next alert */
}

/* ------------------------------------------------------------------ *
 *  triggerAlarm()
 *  Runs a 240-iteration loop (~60 seconds).
 *  Each iteration: buzzes 250ms + animates a bell character on line 2.
 *  If ackFlag becomes 1 (BTN0 pressed) mid-loop: shows CONFIRMED, exits.
 *  If loop completes without ack: shows MISSED, resets ackFlag.
 * ------------------------------------------------------------------ */
void triggerAlarm()
{
        u32 i;
        u32 k=0;        /* column position for bell animation — init to 0 */

        CmdLCD(0x01);
        StrLCD(" -MEDICINE TIME!- ");
        //BuildCGRAM(bellPattern, 16);
				BuildCGRAM(syringePattern, 16); 

        for(i=0; i<240; i++)
        {
                if(ackFlag)
                {
                        IOCLR1 = 1<<BZR_PIN;           /* silence buzzer   */
                        CmdLCD(0x01);
                        StrLCD("  -CONFIRMED!-  ");
                        delay_s(1);
                        CmdLCD(0x01);
                        return;
                }

                /* animate alternating bell character at current column */
                CmdLCD(0xc0+k);
                if(i%2) CharLCD(1);
                else    CharLCD(0);

                k++;
                if(k==16) k=0;

                IOSET1 = 1<<BZR_PIN;     /* buzzer ON         */
								delay_ms(250);
								IOCLR1 = 1<<BZR_PIN;     /* buzzer OFF        */
								delay_ms(250);            /* silent gap        */
                
								/* erase the character just drawn before advancing */
                CmdLCD(0xc0+k-1);
                CharLCD(32);                            /* space            */
        }

        IOCLR1 = 1<<BZR_PIN;                           /* buzzer OFF       */
        CmdLCD(0x01);
        StrLCD("  --MISSED!--  ");
        delay_ms(1000);
        CmdLCD(0x01);
        ackFlag = 0;
}

/* ------------------------------------------------------------------ *
 *  openSettings()
 *  Entered when editFlag==1 (BTN1 was pressed).
 *  Shows menu: 1=Edit Clock  2=Edit Doses  3=Exit
 *  Resets editFlag to 0 on exit so main loop resumes normally.
 * ------------------------------------------------------------------ */
void openSettings(s32 *d1Mn, s32 *d1Hr,
                  s32 *d2Mn, s32 *d2Hr,
                  s32 *d3Mn, s32 *d3Hr)
{
        u32 sel=0;
        if(editFlag)
        {
                CmdLCD(0x01);
                while(1)
                {
                        CmdLCD(0x80);
                        StrLCD("1.CLOCK  3.EXIT");
                        CmdLCD(0xC0);
                        StrLCD("2.DOSES");
                        sel = ReadNUM();
                        switch(sel)
                        {
                                case 1:
                                        RTC();
                                        break;
                                case 2:
                                        DoseMenu(d1Mn, d1Hr,
                                                 d2Mn, d2Hr,
                                                 d3Mn, d3Hr);
                                        break;
                                case 3:
                                        CmdLCD(0x01);
                                        editFlag = 0;
                                        return;
                                default:
                                        showError();
                                        break;
                        }
                }
        }
}
