#include <lpc21xx.h>
#include "kpm_defines.h"
#include "type.h"
#include "lcd.h"
#include "delay.h"

/*
 *  Keypad layout:
 *  [ 7 ][ 8 ][ 9 ][ / ]
 *  [ 4 ][ 5 ][ 6 ][ * ]
 *  [ 1 ][ 2 ][ 3 ][ - ]
 *  [ C ][ 0 ][ = ][ + ]
 *
 *  C = Backspace    = = Confirm/Enter
 */
u8 kpmLUT[4][4] = {
        {'7','8','9','/'},
        {'4','5','6','*'},
        {'1','2','3','-'},
        {'C','0','=','+'}
};

void InitKPM()
{
        IODIR1 |= 0XF<<ROW0;
}

u32 colScan()
{
        if(((IOPIN1>>COL0) & 0XF) < 15)
                return 0;
        else
                return 1;
}

u32 rowCheck()
{
        u32 rno;
        for(rno=0; rno<4; rno++)
        {
                IOPIN1 = (IOPIN1 & ~(0xF<<ROW0)) | ((~(1<<rno)<<ROW0) & (0xF<<ROW0));
                if(colScan()==0)
                        break;
        }
        IOCLR1 = 0XF<<ROW0;
        return rno;
}

u32 colCheck()
{
        u32 cno;
        for(cno=0; cno<4; cno++)
        {
                if(((IOPIN1>>(COL0+cno)) & 1) == 0)
                        break;
        }
        return cno;
}

u32 keyScan()
{
        u32 rno, cno, keyVal;
        while(colScan());
        rno    = rowCheck();
        cno    = colCheck();
        keyVal = kpmLUT[rno][cno];
        while(!colScan());
        return keyVal;
}

/* Read a single digit (0-9). Non-digit returns 0. */
u32 ReadNUM()
{
        u8 key;
        key = keyScan();
        if(key>='0' && key<='9')
                return (key-48);
        return 0;
}

/*
 *  ReadNUMWithDisp()
 *  Reads a multi-digit number displaying each digit on LCD line 2.
 *  '=' confirms.  'C' deletes last digit.
 *
 *  *k == 0 : valid number
 *  *k == 1 : empty input
 *  *k == 2 : invalid key pressed mid-entry
 */
u32 ReadNUMWithDisp(u32 *k)
{
        u32 sum=0;
        s32 c=0;
        u8  key;
        u32 confirmed=0;
        *k = 0;
        while(1)
        {
                key = keyScan();
                if(key>='0' && key<='9')
                {
                        CharLCD(key);
                        sum = sum*10 + (key-48);
                        c++;
                }
                else if(key=='=' && c)
                {
                        confirmed = 1;
                        break;
                }
                else if(key=='C' && c)
                {
                        CmdLCD(0xc0+c-1);
                        CharLCD(' ');
												CmdLCD(0xc0+c-1);
                        sum = sum/10;
                        c--;
                }
								else if(key=='-')   // skip button
                {
                        *k = 3;     // status code for skip
                        return 0;
                }
                else
                {
                        if(!confirmed && c)
                        {
                                *k = 2;
                                return 0;
                        }
                        *k = 1;
                        return 0;
                }
        }
        return sum;
}
