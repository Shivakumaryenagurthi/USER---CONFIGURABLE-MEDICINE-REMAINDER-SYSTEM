/* lcd.c */
#include "lcdDefines.h"
#include "delay.h"
#include "type.h"
#include <lpc21xx.h>

void WriteLCD(u8 data)
{
        IOCLR0 = 1<<RW;
        IOPIN0 = (IOPIN0 & ~(0XFF<<LCD)) | (data<<LCD);
        IOSET0 = 1<<EN;
        delay_us(1);
        IOCLR0 = 1<<EN;
        delay_ms(2);
}

void CmdLCD(u8 cmd)
{
        IOCLR0 = 1<<RS;
        WriteLCD(cmd);
}

void CharLCD(u8 ch)
{
        IOSET0 = 1<<RS;
        WriteLCD(ch);
}

void InitLCD()
{
        IODIR0 |= 0XFF<<LCD;
        IODIR0 |= 1<<RW;
        IODIR0 |= 1<<RS;
        IODIR0 |= 1<<EN;

        delay_ms(15);
        CmdLCD(_8BIT_LINE1);            /* 001DL NF00 */
        delay_ms(5);
        CmdLCD(_8BIT_LINE1);
        delay_us(100);
        CmdLCD(_8BIT_LINE1);
        CmdLCD(_8BIT_LINE2);
        CmdLCD(DISP_ON);                /* 0000 1DCB  */
        CmdLCD(CLEAR_LCD);              /* 0000 0001  */
        CmdLCD(SHIFT_CUR_RIGHT);        /* 0000 01I/DS*/
}

void StrLCD(u8 *str)
{
        while(*str)
        {
                CharLCD(*str++);
        }
}

void IntLCD(u32 n)
{
        u8  num[10];
        s32 i=0;
        if(n==0)
        {
                CharLCD('0');
                return;
        }
        while(n)
        {
                num[i] = (n%10)+48;
                n /= 10;
                i++;
        }
        for(--i; i>=0; --i)
        {
                CharLCD(num[i]);
        }
}

void BuildCGRAM(u8 *ptr, u32 n)
{
        u32 i;
        CmdLCD(0x40);
        for(i=0; i<n; i++)
        {
                CharLCD(ptr[i]);
        }
}

