#ifndef DS1302_H
#define DS1302_H

#include "main.h"
#include "stm32f1xx_it.h"
#include "Timer.h"

typedef struct{
	  GPIO_TypeDef *GPIO_CLK;
	  GPIO_TypeDef *GPIO_DATA;
	  GPIO_TypeDef *GPIO_RESET;
	  uint16_t GPIO_Pin_CLK;
	  uint16_t GPIO_Pin_DATA;
	  uint16_t GPIO_Pin_RESET;
}DS1302_SES_t;

extern DS1302_SES_t ds1302;

void DS1302_Handle(GPIO_TypeDef *GPIO_CLK_t,
	                 GPIO_TypeDef *GPIO_DATA_t,
                   GPIO_TypeDef *GPIO_RESET_t,
                   uint16_t GPIO_Pin_CLK_t, 
                   uint16_t GPIO_Pin_DATA_t,
                   uint16_t GPIO_Pin_RESET_t);
uint8_t BcdToDec(uint8_t num);
uint8_t DecToBcd(uint8_t num);
void setToInput();
void setToOutput();
void DS1302_WriteByte(uint8_t addr,uint8_t data);
uint8_t DS1302_ReadByte(uint8_t num);
void DS1302_SetTime_HMS(uint8_t hour, uint8_t min, uint8_t sec);
void DS1302_GetTime_HMS(uint8_t *hour, uint8_t *min, uint8_t *sec);






















#endif 