/* main.c
 * PILL ALERT — User-Configurable Dose Reminder System
 * Target : LPC21xx (ARM7TDMI) microcontroller
 *
 * Hardware:
 *   LCD     : 16x2 HD44780, 8-bit mode, P0.8-P0.15 data, P0.16-P0.18 ctrl
 *   Keypad  : 4x4 matrix, rows P1.16-P1.19, cols P1.20-P1.23
 *   RTC     : on-chip, PCLK=15MHz -> PREINT=456, PREFRAC=25024
 *   Buzzer  : P1.24
 *   BTN0    : P0.1 (EINT0) — acknowledge dose alarm
 *   BTN1    : P0.3 (EINT1) — open settings menu
 *
 * Startup sequence:
 *   1. InitLCD()        — LCD power-up init
 *   2. InitRTC()        — start RTC with calibrated prescaler
 *   3. InitKPM()        — configure keypad row pins as outputs
 *   4. SetupButtons()   — register EINT0/EINT1 in VIC, buzzer as output
 *   5. showBanner()     — scroll project title across LCD
 *   6. configureDoses() — user enters all 3 dose times via keypad
 *   7. SetRTCTimeInfo() — load initial time into RTC
 *   8. SetRTCDateInfo() — load initial date into RTC
 *   9. while(1)         — main loop: display clock, check alarms, check settings
 */

#include <LPC21xx.H>
#include "type.h"
#include "delay.h"
#include "lcd.h"
#include "rtc.h"
#include "extButtons.h"
#include "kpm.h"
#include "alerts.h"
#include "dose.h"
#include "alarmControl.h"

/* Current time and date — refreshed every loop iteration from RTC */
s32 curHr, curMn, curSc;
s32 curDt, curDw, curMo, curYr;

/* Dose reminder times — set by user at startup, editable via BTN1 menu */
s32 d1Hr=8,  d1Mn=0,  d1Sc=0;   /* Dose 1 default: 08:00:00 */
s32 d2Hr=14, d2Mn=0,  d2Sc=0;   /* Dose 2 default: 14:00:00 */
s32 d3Hr=20, d3Mn=0,  d3Sc=0;   /* Dose 3 default: 20:00:00 */

/*
 * ackFlag  : set to 1 by btn0_isr when user acknowledges an alarm.
 *            Read by triggerAlarm() to show CONFIRMED and stop buzzing.
 *            Reset to 0 by checkDoseAlarm() when no dose time matches.
 *
 * editFlag : set to 1 by btn1_isr when user presses the settings button.
 *            Read by openSettings() which opens the edit menu.
 *            Reset to 0 by openSettings() on exit.
 *
 * Both are volatile — written by ISRs and read in the main loop.
 */
volatile u32 ackFlag  = 0;
volatile u32 editFlag = 0;

int main()
{
        /* ---- hardware initialisation ---- */
        InitLCD();                      /* LCD power-up sequence                */
        InitRTC();                      /* start RTC with calibrated prescaler  */
        InitKPM();                      /* keypad row pins as outputs           */
        SetupButtons();                 /* EINT0 + EINT1 in VIC, buzzer output  */

        /* ---- startup ---- */
        showBanner();                   /* scroll project title across LCD      */
				 //configureDateTime();   /* user enters current time & date */
         //configureDoses(&d1Mn, &d1Hr,   /* user sets all 3 dose times via keypad*/
                   //   &d2Mn, &d2Hr,
                   //   &d3Mn, &d3Hr);

        /* load initial time and date into the RTC */
				CmdLCD(0x01);
        SetRTCTimeInfo(20, 40, 00);
        SetRTCDateInfo(16, 2, 3, 2026); /* 14 Mar 2026, Saturday (DOW=6)       */
				// configureDoses(&d1Mn, &d1Hr,   /* user sets all 3 dose times via keypad*/
                   //   &d2Mn, &d2Hr,
                    //  &d3Mn, &d3Hr);

        /* ---- main loop — runs forever ---- */
        while(1)
        {
                /* 1. read current time from RTC and show HH:MM:SS on LCD line 1 */
                GetRTCTimeInfo(&curHr, &curMn, &curSc);
                DisplayRTCTime(curHr, curMn, curSc);

                /* 2. read current date from RTC and show DAY DD/MM/YYYY on LCD  */
                GetRTCDateInfo(&curDt, &curDw, &curMo, &curYr);
                DisplayRTCDate(curDt, curDw, curMo, curYr);

                /* 3. check if any dose time matches current second — buzz if so */
                checkDoseAlarm(d1Mn, d1Hr, d1Sc,
                               d2Mn, d2Hr, d2Sc,
                               d3Mn, d3Hr, d3Sc,
                               curHr, curMn, curSc);

                /* 4. check if settings button was pressed — open menu if so     */
                openSettings(&d1Mn, &d1Hr,
                             &d2Mn, &d2Hr,
                             &d3Mn, &d3Hr);
        }
}
