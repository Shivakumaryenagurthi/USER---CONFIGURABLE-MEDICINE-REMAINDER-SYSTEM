/* dose.c
 * Dose-time configuration — set, edit, and display reminder times
 * for all three dose slots via keypad and LCD.
 */
#include <lpc21xx.h>
#include "type.h"
#include "lcd.h"
#include "delay.h"
#include "kpm.h"
#include "alerts.h"
#include "dose.h"

/* ------------------------------------------------------------------ *
 *  printDoseTime()
 *  Outputs HH:MM at the current cursor position.
 * ------------------------------------------------------------------ */
void printDoseTime(s32 hr, s32 mn)
{
        CharLCD(hr/10+48);
        CharLCD(hr%10+48);
        CharLCD(':');
        CharLCD(mn/10+48);
        CharLCD(mn%10+48);
}

/* ------------------------------------------------------------------ *
 *  showDoseTime()
 *  Shows "DOSE <slot>" on line 1 and HH:MM on line 2 for 1 second.
 * ------------------------------------------------------------------ */
void showDoseTime(s32 hr, s32 mn, s32 slot)
{
        CmdLCD(0x01);
        StrLCD("DOSE ");
        IntLCD(slot);
        CmdLCD(0xc0);
        printDoseTime(hr, mn);
        delay_ms(1000);
        CmdLCD(0x01);
}

/* ------------------------------------------------------------------ *
 *  setDoseHour()
 *  Prompts for a new hour value (0-23) for the given slot.
 *  Updates *hr on success; shows error and retries on invalid input.
 * ------------------------------------------------------------------ */
void setDoseHour(s32 *hr, s32 *mn, s32 slot)
{
        s32 val=0;
        u32 k=0;
        HOUR_PROMPT:
                CmdLCD(0x01);
                CharLCD('D');
                IntLCD(slot);
                StrLCD(" HOUR [0-23]");
                CmdLCD(0xc0);
                val = ReadNUMWithDisp(&k);
								if(k==3) return; 
                if(val<0 || val>23)
                {
                        showError();
                        goto HOUR_PROMPT;
                }
                if(k)
                {
                        if(k==2) showUsage();
                        else     showNoInput();
                        goto HOUR_PROMPT;
                }
                *hr = val;
                CmdLCD(0x01);
                StrLCD("DOSE ");
                IntLCD(slot);
                CmdLCD(0xc0);
                printDoseTime(*hr, *mn);
                StrLCD("  SAVED");
                delay_ms(1000);
                CmdLCD(0x01);
}

/* ------------------------------------------------------------------ *
 *  setDoseMin()
 *  Prompts for a new minute value (0-59) for the given slot.
 *  Updates *mn on success; shows error and retries on invalid input.
 * ------------------------------------------------------------------ */
void setDoseMin(s32 *hr, s32 *mn, s32 slot)
{
        s32 val=0;
        u32 k=0;
        MIN_PROMPT:
                CmdLCD(0x01);
                CharLCD('D');
                IntLCD(slot);
                StrLCD(" MIN [0-59]");
                CmdLCD(0xc0);
                val = ReadNUMWithDisp(&k);
								if(k==3) return; 
                if(val<0 || val>59)
                {
                        showError();
                        goto MIN_PROMPT;
                }
                if(k)
                {
                        if(k==2) showUsage();
                        else     showNoInput();
                        goto MIN_PROMPT;
                }
                *mn = val;
                CmdLCD(0x01);
                StrLCD("DOSE ");
                IntLCD(slot);
                CmdLCD(0xc0);
                printDoseTime(*hr, *mn);
                StrLCD("  SAVED");
                delay_ms(1000);
                CmdLCD(0x01);
}

/* ------------------------------------------------------------------ *
 *  EditDose1 / EditDose2 / EditDose3
 *  Sub-menu for each dose slot.
 *  1=Hour  2=Minute  3=Display  4=Exit
 * ------------------------------------------------------------------ */
void EditDose1(s32 *d1Hr, s32 *d1Mn)
{
        s32 sel=0;
        CmdLCD(0x01);
        while(1)
        {
                CmdLCD(0x80);
                StrLCD("   -- DOSE 1 --");
                CmdLCD(0xc0);
                StrLCD("1.H 2.M 3.D 4.E");
                sel = ReadNUM();
                if(sel==1)      { setDoseHour(d1Hr, d1Mn, 1); }
                else if(sel==2) { setDoseMin (d1Hr, d1Mn, 1); }
                else if(sel==3) { showDoseTime(*d1Hr, *d1Mn, 1); }
                else if(sel==4) { CmdLCD(0x01); return; }
                else            { showError(); }
        }
}

void EditDose2(s32 *d2Hr, s32 *d2Mn)
{
        s32 sel=0;
        CmdLCD(0x01);
        while(1)
        {
                CmdLCD(0x80);
                StrLCD("   -- DOSE 2 --");
                CmdLCD(0xc0);
                StrLCD("1.H 2.M 3.D 4.E");
                sel = ReadNUM();
                if(sel==1)      { setDoseHour(d2Hr, d2Mn, 2); }
                else if(sel==2) { setDoseMin (d2Hr, d2Mn, 2); }
                else if(sel==3) { showDoseTime(*d2Hr, *d2Mn, 2); }
                else if(sel==4) { CmdLCD(0x01); return; }
                else            { showError(); }
        }
}

void EditDose3(s32 *d3Hr, s32 *d3Mn)
{
        s32 sel=0;
        CmdLCD(0x01);
        while(1)
        {
                CmdLCD(0x80);
                StrLCD("   -- DOSE 3 --");
                CmdLCD(0xc0);
                StrLCD("1.H 2.M 3.D 4.E");
                sel = ReadNUM();
                if(sel==1)      { setDoseHour(d3Hr, d3Mn, 3); }
                else if(sel==2) { setDoseMin (d3Hr, d3Mn, 3); }
                else if(sel==3) { showDoseTime(*d3Hr, *d3Mn, 3); }
                else if(sel==4) { CmdLCD(0x01); return; }
                else            { showError(); }
        }
}

/* ------------------------------------------------------------------ *
 *  DoseMenu()
 *  Top-level dose management menu.
 *  1=Dose1  2=Dose2  3=Dose3  4=Exit
 * ------------------------------------------------------------------ */
void DoseMenu(s32 *d1Mn, s32 *d1Hr,
              s32 *d2Mn, s32 *d2Hr,
              s32 *d3Mn, s32 *d3Hr)
{
        s32 sel=0;
        CmdLCD(0x01);
        while(1)
        {
                CmdLCD(0x80);
                StrLCD("1.D1 2.D2 3.D3");
                CmdLCD(0xc0);
                StrLCD("4.EXIT");
                sel = ReadNUM();
                switch(sel)
                {
                        case 1: EditDose1(d1Hr, d1Mn); break;
                        case 2: EditDose2(d2Hr, d2Mn); break;
                        case 3: EditDose3(d3Hr, d3Mn); break;
                        case 4: CmdLCD(0x01); return;
                        default: showError(); break;
                }
        }
}

/* ------------------------------------------------------------------ *
 *  configureDoses()
 *  Called once at startup. Forces the user to set hour and minute
 *  for all 3 dose slots before the main loop begins.
 * ------------------------------------------------------------------ */
void configureDoses(s32 *d1Mn, s32 *d1Hr,
                    s32 *d2Mn, s32 *d2Hr,
                    s32 *d3Mn, s32 *d3Hr)
{
        CmdLCD(0x01);
        StrLCD("-CONFIGURE DOSE-");
        CmdLCD(0xc0);
        StrLCD("    TIMES      ");
        delay_ms(1000);
        CmdLCD(0x01);

        setDoseHour(d1Hr, d1Mn, 1);
        setDoseMin (d1Hr, d1Mn, 1);

        setDoseHour(d2Hr, d2Mn, 2);
        setDoseMin (d2Hr, d2Mn, 2);

        setDoseHour(d3Hr, d3Mn, 3);
        setDoseMin (d3Hr, d3Mn, 3);
}
