#include "Timer.h"

Timer_t  timer;

void Timer_insert(TIM_HandleTypeDef *htim_t) {
	timer.htim = htim_t;
}

void delay_us(uint16_t us) {
	 HAL_TIM_Base_Start(timer.htim);
	 timer.htim->Instance->CNT = 0;
	 while(timer.htim->Instance->CNT < us) {
	 }
	 HAL_TIM_Base_Stop(timer.htim);
}

void delay_ms(uint16_t ms) {
	 uint16_t i = 0;
	 for(i = 0;i < ms;i++) {
		  delay_us(1000);
	 }
}