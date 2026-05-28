/* alerts.c
 * Short LCD feedback messages shown during user input.
 */
#include "delay.h"
#include "lcd.h"

/* Shown when user presses '=' without entering any digit first */
void showNoInput()
{
        CmdLCD(0x01);
        StrLCD("--ENTER VALUE--");
        delay_ms(1000);
        CmdLCD(0x01);
}

/* Shown when an out-of-range number or unrecognised menu key is entered */
void showError()
{
        CmdLCD(0x01);
        StrLCD(" --INVALID!--  ");
        delay_ms(1000);
        CmdLCD(0x01);
}

/* Shown when a non-numeric key interrupts a number entry in progress */
void showUsage()
{
        CmdLCD(0x01);
        StrLCD("TYPE NUM THEN");
        CmdLCD(0xc0);
        StrLCD("PRESS '='");
        delay_ms(1000);
        CmdLCD(0x01);
}

/* Scrolling banner displayed once at startup */
/*void showBanner()
{
        u32 i=0;
        u8  msg[] = " MEDICINE -  REMINDER SYSTEM  ";
        CmdLCD(0x01);
        for(i=0; i<20; i++)
        {
                CmdLCD(0x80);
                StrLCD(msg+i);
                delay_ms(60);
        }
}*/
void showBanner(void)
{
    u8 msg[] = " MEDICINE - REMINDER SYSTEM ";
    u32 i;
    u8 j;
    u8 width = 16;

    for(i = 0; msg[i + width] != '\0'; i++)
    {
        CmdLCD(0x80);

        for(j = 0; j < width; j++)
        {
            CharLCD(msg[i + j]);
        }

        delay_ms(60);
    }
}
