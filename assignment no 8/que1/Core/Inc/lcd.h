#ifndef LCD_H
#define LCD_H

#include "main.h"

void lcd_init(void);
void lcd_send_cmd(char cmd);
void lcd_send_data(char data);

#endif
