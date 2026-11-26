#ifndef DELAY_US_H
#define DELAY_US_H

#include "main.h"
#include "stm32f1xx_it.h"

typedef struct{
	 TIM_HandleTypeDef *htim;
}Timer_t;

extern Timer_t  timer;

void Timer_insert(TIM_HandleTypeDef *htim_t);
void delay_us(uint16_t us);
void delay_ms(uint16_t ms);

#endif 