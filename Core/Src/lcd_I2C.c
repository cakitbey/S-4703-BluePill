/*
 * lcd_I2C.c
 *
 *  Created on: Dec 12, 2026
 *      Author: Sevilay
 */
#include "main.h"
#include "stdio.h"
#include "stdint.h"
#include "lcd_I2C.h"

extern I2C_HandleTypeDef hi2c1;

void lcd_nibble(uint8_t veri, uint8_t rs){

    uint8_t txdata[2];
    uint8_t b = (veri & 0xF0) | LCD_ISIK | rs;   // veri + ışık + RS

    txdata[0] = b | LCD_E;   // E = 1
    txdata[1] = b;       // E = 0
    HAL_I2C_Master_Transmit(&hi2c1, LCD_ADRES, txdata, 2, 1000);

}
void lcd_cmd(uint8_t cmd){

	lcd_nibble(cmd & 0xF0 ,0);
	lcd_nibble((cmd<<4) & 0xF0 ,0);

}
void lcd_data(uint8_t data){

	lcd_nibble(data & 0xF0 ,1);
	lcd_nibble((data<<4) & 0xF0 ,1);

}
void lcd_init(){
	HAL_Delay(50);

	lcd_nibble(0x30, 0); HAL_Delay(5);
	lcd_nibble(0x30, 0); HAL_Delay(5);
	lcd_nibble(0x30, 0); HAL_Delay(5);
	lcd_nibble(0x20, 0);

	lcd_cmd(0x28);
	lcd_cmd(0x08);
	lcd_cmd(0x01);
	HAL_Delay(2);
	lcd_cmd(0x06);
	lcd_cmd(0x0C);

}
void lcd_print(char *s){
	while (*s != '\0')
	    {
	        lcd_data(*s);
	        s++;
	    }

}
void lcd_goto(uint8_t satir, uint8_t sutun){

	  if (satir == 2)
		sutun += 0x40;
	    lcd_cmd(0x80 | sutun);
}
