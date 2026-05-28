#include "type.h"
#include <lpc21xx.h>
#include "lcdDefines.h"
#include "lcd.h"
#include "delay.h"
#include "alerts.h"
#include "kpm.h"

/*
 *  FOSC  = 12 MHz  |  CCLK = 60 MHz  |  PCLK = 15 MHz
 *  PREINT  = int(PCLK/32768) - 1 = 456
 *  PREFRAC = PCLK - ((PREINT+1)*32768) = 25024
 */
#define FOSC        12000000
#define CCLK        (5*FOSC)
#define PCLK        (CCLK/4)
#define PREINT_VAL  ((int)(PCLK/32768) - 1)
#define PREFRAC_VAL (PCLK - ((PREINT_VAL+1)*32768))

u8 str[][4] = {"SUN","MON","TUE","WED","THU","FRI","SAT"};

void InitRTC()
{
        CCR     = 1<<1;         /* CTCRST - reset cycle counter */
        PREINT  = 456;
        PREFRAC = 25024;
        CCR     = 1<<0;         /* CLKEN  - start clock         */
}

void GetRTCTimeInfo(s32 *hour, s32 *min, s32 *sec)
{
        *sec  = SEC;
        *min  = MIN;
        *hour = HOUR;
}

void SetRTCTimeInfo(s32 hour, s32 min, s32 sec)
{
	
        HOUR = hour;
        MIN  = min;
        SEC  = sec;
}

void DisplayRTCTime(s32 hour, s32 min, s32 sec)
{
        CmdLCD(GOTO_LINE1_POS0);
        CharLCD(hour/10+48);
        CharLCD(hour%10+48);
        CharLCD(':');
        CharLCD(min/10+48);
        CharLCD(min%10+48);
        CharLCD(':');
        CharLCD(sec/10+48);
        CharLCD(sec%10+48);
}

void GetRTCDateInfo(s32 *date, s32 *day, s32 *month, s32 *year)
{
        *date  = DOM;
        *day   = DOW;
        *month = MONTH;
        *year  = YEAR;
}

void SetRTCDateInfo(s32 date, s32 day, s32 month, s32 year)
{
        DOM   = date;
        DOW   = day;
        MONTH = month;
        YEAR  = year;
}

void DisplayRTCDate(s32 date, s32 day, s32 month, s32 year)
{
        CmdLCD(0x80+10);
        StrLCD(str[day]);
        CmdLCD(GOTO_LINE2_POS0);
        CharLCD(date/10+48);
        CharLCD(date%10+48);
        CharLCD('/');
        CharLCD(month/10+48);
        CharLCD(month%10+48);
        CharLCD('/');
        IntLCD(year);
}

/*
 *  RTC()
 *  Interactive edit menu:
 *  1=Hr  2=Min  3=Sec  4=Date  5=Day  6=Month  7=Year  8=Exit
 */
void RTC()
{
        s32 x;
        u32 k=0;
        CmdLCD(0x01);
        while(1)
        {
                CmdLCD(0x80);
                StrLCD("1.H 2.M 3.S 4.D");
                CmdLCD(0XC0);
                StrLCD("5.D 6.M 7.Y 8.E");
                x = ReadNUM();
                switch(x)
                {
                        case 1:
                                CmdLCD(0x01);
                                HOURINPUT:
                                CmdLCD(0x80);
                                StrLCD("HOURS [0-23]");
                                CmdLCD(0xc0);
                                x = ReadNUMWithDisp(&k);
                                if(x<0 || x>23)
                                {
                                        showError();
                                        goto HOURINPUT;
                                }
                                if(k)
                                {
                                        if(k==2) showUsage();
                                        else     showNoInput();
                                        goto HOURINPUT;
                                }
                                HOUR = x;
                                CmdLCD(0x01);
                                break;

                        case 2:
                                CmdLCD(0x01);
                                MININPUT:
                                CmdLCD(0x80);
                                StrLCD("MINUTES [0-59]");
                                CmdLCD(0xc0);
                                x = ReadNUMWithDisp(&k);
                                if(x<0 || x>59)
                                {
                                        showError();
                                        goto MININPUT;
                                }
                                if(k)
                                {
                                        if(k==2) showUsage();
                                        else     showNoInput();
                                        goto MININPUT;
                                }
                                MIN = x;
                                CmdLCD(0x01);
                                break;

                        case 3:
                                CmdLCD(0x01);
                                SECINPUT:
                                CmdLCD(0x80);
                                StrLCD("SECONDS [0-59]");
                                CmdLCD(0xc0);
                                x = ReadNUMWithDisp(&k);
                                if(x<0 || x>59)
                                {
                                        showError();
                                        goto SECINPUT;
                                }
                                if(k)
                                {
                                        if(k==2) showUsage();
                                        else     showNoInput();
                                        goto SECINPUT;
                                }
                                SEC = x;
                                CmdLCD(0x01);
                                break;

                        case 4:
                                CmdLCD(0x01);
                                DATEINPUT:
                                CmdLCD(0x80);
                                StrLCD("DATE [1-31]");
                                CmdLCD(0xc0);
                                x = ReadNUMWithDisp(&k);
                                if(k)
                                {
                                        if(k==2) showUsage();
                                        else     showNoInput();
                                        goto DATEINPUT;
                                }
                                if(x<1 || x>31)
                                {
                                        showError();
                                        goto DATEINPUT;
                                }
                                DOM = x;
                                CmdLCD(0x01);
                                break;

                        case 5:
                                CmdLCD(0x01);
                                DAYINPUT:
                                CmdLCD(0x80);
                                StrLCD("DAY [1-7]");
                                CmdLCD(0xc0);
                                StrLCD("1=SUN  7=SAT");
                                x = ReadNUMWithDisp(&k);
                                if(k)
                                {
                                        if(k==2) showUsage();
                                        else     showNoInput();
                                        goto DAYINPUT;
                                }
                                if(x<1 || x>7)
                                {
                                        showError();
                                        goto DAYINPUT;
                                }
                                DOW = x-1;
                                CmdLCD(0x01);
                                break;

                        case 6:
                                CmdLCD(0x01);
                                MONTHINPUT:
                                CmdLCD(0x80);
                                StrLCD("MONTH [1-12]");
                                CmdLCD(0xc0);
                                x = ReadNUMWithDisp(&k);
                                if(k)
                                {
                                        if(k==2) showUsage();
                                        else     showNoInput();
                                        goto MONTHINPUT;
                                }
                                if(x<1 || x>12)
                                {
                                        showError();
                                        goto MONTHINPUT;
                                }
                                MONTH = x;
                                CmdLCD(0x01);
                                break;

                        case 7:
                                CmdLCD(0x01);
                                YEARINPUT:
                                CmdLCD(0x80);
                                StrLCD("YEAR[2000-2099]");
                                CmdLCD(0xc0);
                                x = ReadNUMWithDisp(&k);
                                if(k)
                                {
                                        if(k==2) showUsage();
                                        else     showNoInput();
                                        goto YEARINPUT;
                                }
                                if(x<2000 || x>2099)
                                {
                                        showError();
                                        goto YEARINPUT;
                                }
                                YEAR = x;
                                CmdLCD(0x01);
                                break;

                        case 8:
                                CmdLCD(0x01);
                                return;

                        default:
                                showError();
                                break;
                }
        }
}
/*
 *  configureDateTime()
 *  Called once at startup before the main loop.
 *  Prompts the user to enter the current time and date field by field
 *  via the keypad, then writes all values into the RTC registers.
 *  Input style matches configureDoses() -- same validation and goto retry loops.
 */
void configureDateTime()
{
        s32 x;
        u32 k=0;

        /* ---- announce ---- */
        CmdLCD(0x01);
        StrLCD("-SET DATE & TIME");
        CmdLCD(0xc0);
        StrLCD("ENTER CURRENT   ");
        delay_ms(1200);
        CmdLCD(0x01);

        /* ---- HOUR ---- */
        CDATE_HOUR:
        CmdLCD(0x01);
        StrLCD("CURRENT HOUR");
        CmdLCD(0xc0);
        StrLCD("[0-23]: ");
        x = ReadNUMWithDisp(&k);
        if(x<0 || x>23)
        {
                showError();
                goto CDATE_HOUR;
        }
        if(k)
        {
                if(k==2) showUsage();
                else     showNoInput();
                goto CDATE_HOUR;
        }
        HOUR = x;
        CmdLCD(0x01);
        StrLCD("HOUR SET: ");
        CharLCD(x/10+48); CharLCD(x%10+48);
        delay_ms(700);

        /* ---- MINUTE ---- */
        CDATE_MIN:
        CmdLCD(0x01);
        StrLCD("CURRENT MIN");
        CmdLCD(0xc0);
        StrLCD("[0-59]: ");
        x = ReadNUMWithDisp(&k);
        if(x<0 || x>59)
        {
                showError();
                goto CDATE_MIN;
        }
        if(k)
        {
                if(k==2) showUsage();
                else     showNoInput();
                goto CDATE_MIN;
        }
        MIN = x;
        CmdLCD(0x01);
        StrLCD("MIN SET: ");
        CharLCD(x/10+48); CharLCD(x%10+48);
        delay_ms(700);

        /* ---- SECOND ---- */
        CDATE_SEC:
        CmdLCD(0x01);
        StrLCD("CURRENT SEC");
        CmdLCD(0xc0);
        StrLCD("[0-59]: ");
        x = ReadNUMWithDisp(&k);
        if(x<0 || x>59)
        {
                showError();
                goto CDATE_SEC;
        }
        if(k)
        {
                if(k==2) showUsage();
                else     showNoInput();
                goto CDATE_SEC;
        }
        SEC = x;
        CmdLCD(0x01);
        StrLCD("SEC SET: ");
        CharLCD(x/10+48); CharLCD(x%10+48);
        delay_ms(700);

        /* ---- DATE ---- */
        CDATE_DATE:
        CmdLCD(0x01);
        StrLCD("CURRENT DATE");
        CmdLCD(0xc0);
        StrLCD("[1-31]: ");
        x = ReadNUMWithDisp(&k);
        if(k)
        {
                if(k==2) showUsage();
                else     showNoInput();
                goto CDATE_DATE;
        }
        if(x<1 || x>31)
        {
                showError();
                goto CDATE_DATE;
        }
        DOM = x;
        CmdLCD(0x01);
        StrLCD("DATE SET: ");
        CharLCD(x/10+48); CharLCD(x%10+48);
        delay_ms(700);

        /* ---- DAY OF WEEK ---- */
        CDATE_DAY:
        CmdLCD(0x01);
        StrLCD("DAY OF WEEK");
        CmdLCD(0xc0);
        StrLCD("1=SUN..7=SAT: ");
        x = ReadNUMWithDisp(&k);
        if(k)
        {
                if(k==2) showUsage();
                else     showNoInput();
                goto CDATE_DAY;
        }
        if(x<1 || x>7)
        {
                showError();
                goto CDATE_DAY;
        }
        DOW = x-1;              /* register is 0-based: 0=Sun ... 6=Sat */
        CmdLCD(0x01);
        StrLCD("DAY SET: ");
        StrLCD(str[DOW]);       /* show 3-letter name as confirmation */
        delay_ms(700);

        /* ---- MONTH ---- */
        CDATE_MON:
        CmdLCD(0x01);
        StrLCD("CURRENT MONTH");
        CmdLCD(0xc0);
        StrLCD("[1-12]: ");
        x = ReadNUMWithDisp(&k);
        if(k)
        {
                if(k==2) showUsage();
                else     showNoInput();
                goto CDATE_MON;
        }
        if(x<1 || x>12)
        {
                showError();
                goto CDATE_MON;
        }
        MONTH = x;
        CmdLCD(0x01);
        StrLCD("MONTH SET: ");
        CharLCD(x/10+48); CharLCD(x%10+48);
        delay_ms(700);

        /* ---- YEAR ---- */
        CDATE_YR:
        CmdLCD(0x01);
        StrLCD("CURRENT YEAR");
        CmdLCD(0xc0);
        StrLCD("[2000-2099]: ");
        x = ReadNUMWithDisp(&k);
        if(k)
        {
                if(k==2) showUsage();
                else     showNoInput();
                goto CDATE_YR;
        }
        if(x<2000 || x>2099)
        {
                showError();
                goto CDATE_YR;
        }
        YEAR = x;

        /* ---- summary confirmation screen ---- */
        CmdLCD(0x01);
        CharLCD(HOUR/10+48); CharLCD(HOUR%10+48); CharLCD(':');
        CharLCD(MIN/10+48);  CharLCD(MIN%10+48);  CharLCD(':');
        CharLCD(SEC/10+48);  CharLCD(SEC%10+48);
        CmdLCD(0xc0);
        CharLCD(DOM/10+48);   CharLCD(DOM%10+48);   CharLCD('/');
        CharLCD(MONTH/10+48); CharLCD(MONTH%10+48); CharLCD('/');
        IntLCD(YEAR);
        delay_ms(1500);
        CmdLCD(0x01);
}
