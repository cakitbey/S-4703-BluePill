/*
 * si4703.h
 *
 *  Created on: Dec 13, 2026
 *      Author: Sevilay
 */

#ifndef INC_SI4703_H_
#define INC_SI4703_H_

#include "main.h"
#include "stdio.h"
#include "stdint.h"

#define si4703Addr 0x10 << 1

extern uint16_t si_reg[16];


void si4703_reset();
void si4703_read();
void si4703_write();
void si4703_init();
void si4703_tune(float frekans);



#endif /* INC_SI4703_H_ */
