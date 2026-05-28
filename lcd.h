//lcd.h
#ifndef LCD_H
#define LCD_H

#include "type.h"

void WriteLCD(u8 data);
void CmdLCD(u8 cmd);
void CharLCD(u8 ch);
void InitLCD(void);
void StrLCD(u8 *str);
void IntLCD(u32 n);
void BuildCGRAM(u8 *ptr, u32 n);

#endif
