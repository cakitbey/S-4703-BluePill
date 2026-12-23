/*
 * lcd_I2C.h
 *
 *  Created on: Dec 12, 2026
 *      Author: Sevilay
 */

#ifndef INC_LCD_I2C_H_
#define INC_LCD_I2C_H_

#include "main.h"
#include "stdio.h"
#include "stdint.h"

#define LCD_ADRES (0x27 << 1)

#define LCD_ISIK 0x08
#define LCD_E 0x04
#define LCD_RW 0x02
#define LCD_RS 0x01

void lcd_nibble(uint8_t veri, uint8_t rs);
void lcd_cmd(uint8_t cmd);
void lcd_data(uint8_t data);
void lcd_init();
void lcd_print(char *s);
void lcd_goto(uint8_t satir, uint8_t sutun);


#endif /* INC_LCD_I2C_H_ */
