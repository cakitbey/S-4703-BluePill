/*
 * si4703.c
 *
 *  Created on: Dec 13, 2026
 *      Author: Sevilay
 */
#include "main.h"
#include "stdio.h"
#include "stdint.h"
#include "si4703.h"

extern I2C_HandleTypeDef hi2c1;

uint16_t si_reg[16];


void si4703_reset(){
		HAL_I2C_DeInit(&hi2c1);
		GPIO_InitTypeDef GPIO_InitStruct = {0};

		GPIO_InitStruct.Pin = GPIO_PIN_7;
		GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
		GPIO_InitStruct.Pull = GPIO_NOPULL;
		GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
		HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

		GPIO_InitStruct.Pin = GPIO_PIN_6;
		GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
		GPIO_InitStruct.Pull = GPIO_NOPULL;
		GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
		HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

		  HAL_GPIO_WritePin(GPIOB, GPIO_PIN_6, GPIO_PIN_SET);
		  HAL_GPIO_WritePin(GPIOB, GPIO_PIN_7, GPIO_PIN_RESET);
		  HAL_GPIO_WritePin(GPIOB, GPIO_PIN_0, GPIO_PIN_RESET);
		  HAL_Delay(2);
		  HAL_GPIO_WritePin(GPIOB, GPIO_PIN_0, GPIO_PIN_SET);
		  HAL_Delay(5);
		  HAL_I2C_Init(&hi2c1);
}
void si4703_read(void)
{
    uint8_t buf[32];
    HAL_I2C_Master_Receive(&hi2c1, si4703Addr, buf, 32, 1000);

    for (int i = 0; i < 16; i++)
    {
        int reg = i + 10;
        if (reg >= 16) reg = reg - 16;   // 16 → 0, 17 → 1 ...

        si_reg[reg] = (uint16_t)((buf[2*i] << 8) | buf[2*i+1]);
    }
}
void si4703_write(){

	uint8_t buf[12];
	for(int i=0; i<6 ;i++){

		buf[2*i]     = si_reg[i + 2] >> 8;
		buf[2*i + 1] = si_reg[i + 2] & 0xFF;

	}
	HAL_I2C_Master_Transmit(&hi2c1, si4703Addr, buf,12, 1000);
}
void si4703_init(){
    si4703_reset();

    // ADIM 1: sadece kristal
    si4703_read();
    si_reg[0x07] = 0x8100;
    si4703_write();
    HAL_Delay(500);

    // ADIM 2: çipi aç
    si4703_read();
    si_reg[0x02] = 0x4001;
    si_reg[0x04] |= (1 << 11);   // DE: Türkiye için 50 µs
    si4703_write();
    HAL_Delay(110);

}
void si4703_tune(float frekans){
    uint16_t chan = (frekans - 87.5) / 0.1 + 0.5;

    // 1) Ayarlamayı başlat
    si4703_read();
    si_reg[0x05] &= 0xFF00;
    si_reg[0x05] |= 0x0015;
    si_reg[0x03] = 0x8000 | chan;   // TUNE = 1
    si4703_write();

    // 2) Çip ayarlarken bekle
    HAL_Delay(100);

    // 3) Ayarlamayı bitir
    si4703_read();
    si_reg[0x03] &= ~0x8000;        // TUNE = 0
    si4703_write();
}
