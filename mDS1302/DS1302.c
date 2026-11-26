#include "DS1302.h"

DS1302_SES_t ds1302;

void DS1302_Handle(GPIO_TypeDef *GPIO_CLK_t,
	                 GPIO_TypeDef *GPIO_DATA_t,
                   GPIO_TypeDef *GPIO_RESET_t,
                   uint16_t GPIO_Pin_CLK_t, 
                   uint16_t GPIO_Pin_DATA_t,
                   uint16_t GPIO_Pin_RESET_t) {
	 ds1302.GPIO_CLK = GPIO_CLK_t;
	 ds1302.GPIO_DATA = GPIO_DATA_t;
   ds1302.GPIO_RESET = GPIO_RESET_t;
	 ds1302.GPIO_Pin_CLK = GPIO_Pin_CLK_t;
	 ds1302.GPIO_Pin_DATA = GPIO_Pin_DATA_t;
	 ds1302.GPIO_Pin_RESET = GPIO_Pin_RESET_t;
}
									 
uint8_t BcdToDec(uint8_t num) {
	 return ((num >> 4)*10) + (num & 0x0F);
}

uint8_t DecToBcd(uint8_t num) {
	 return ((num / 10) << 4) | (num % 10);
}

void setToInput() {
	   GPIO_InitTypeDef GPIO_InitStruct = {0};
		 /*Configure GPIO pin : PA1 */
     GPIO_InitStruct.Pin = ds1302.GPIO_Pin_DATA;
     GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
     GPIO_InitStruct.Pull = GPIO_NOPULL;
     HAL_GPIO_Init(ds1302.GPIO_DATA, &GPIO_InitStruct);
}

void setToOutput() {
	   GPIO_InitTypeDef GPIO_InitStruct = {0};
     /*Configure GPIO pins : PA0 PA2 */
     GPIO_InitStruct.Pin = ds1302.GPIO_Pin_DATA;
     GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
     GPIO_InitStruct.Pull = GPIO_NOPULL;
     GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
     HAL_GPIO_Init(ds1302.GPIO_DATA, &GPIO_InitStruct);
}

void DS1302_WriteByte(uint8_t addr,uint8_t data) {
	 setToOutput();
	  HAL_GPIO_WritePin(ds1302.GPIO_RESET,ds1302.GPIO_Pin_RESET, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(ds1302.GPIO_CLK,ds1302.GPIO_Pin_CLK, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(ds1302.GPIO_RESET,ds1302.GPIO_Pin_RESET, GPIO_PIN_SET);
    delay_us(2);
	 uint8_t i = 0;
	 for(i = 0;i<8;i++) {
		 HAL_GPIO_WritePin(ds1302.GPIO_DATA,ds1302.GPIO_Pin_DATA,(addr & 0x01)?GPIO_PIN_SET:GPIO_PIN_RESET);
     addr = addr >> 1;
     HAL_GPIO_WritePin(ds1302.GPIO_CLK,ds1302.GPIO_Pin_CLK,GPIO_PIN_SET);
     delay_us(2);
     HAL_GPIO_WritePin(ds1302.GPIO_CLK, ds1302.GPIO_Pin_CLK, GPIO_PIN_RESET);
     delay_us(2);	 
	 }
	 for(i = 0;i<8;i++) {
		 HAL_GPIO_WritePin(ds1302.GPIO_DATA,ds1302.GPIO_Pin_DATA,(data & 0x01)?GPIO_PIN_SET:GPIO_PIN_RESET);
     data = data >> 1;
     HAL_GPIO_WritePin(ds1302.GPIO_CLK,ds1302.GPIO_Pin_CLK,GPIO_PIN_SET);
     delay_us(2);
     HAL_GPIO_WritePin(ds1302.GPIO_CLK, ds1302.GPIO_Pin_CLK, GPIO_PIN_RESET);
     delay_us(2);	 
	 }
     HAL_GPIO_WritePin(ds1302.GPIO_RESET,ds1302.GPIO_Pin_RESET, GPIO_PIN_RESET);
    delay_us(2);
}

uint8_t DS1302_ReadByte(uint8_t num) {
	 setToOutput();
	  HAL_GPIO_WritePin(ds1302.GPIO_RESET,ds1302.GPIO_Pin_RESET, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(ds1302.GPIO_CLK,ds1302.GPIO_Pin_CLK, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(ds1302.GPIO_RESET,ds1302.GPIO_Pin_RESET, GPIO_PIN_SET);
    delay_us(2);
	 uint8_t i = 0;
	 for(i = 0;i<8;i++) {
		 HAL_GPIO_WritePin(ds1302.GPIO_DATA,ds1302.GPIO_Pin_DATA,(num & 0x01)?GPIO_PIN_SET:GPIO_PIN_RESET);
     num = num >> 1;
     HAL_GPIO_WritePin(ds1302.GPIO_CLK,ds1302.GPIO_Pin_CLK,GPIO_PIN_SET);
     delay_us(2);
		 if(i == 7) {
			  setToInput();
		 }
     HAL_GPIO_WritePin(ds1302.GPIO_CLK, ds1302.GPIO_Pin_CLK, GPIO_PIN_RESET);
     delay_us(2);	
	 }
	 uint8_t data = 0;
	 uint8_t  j = 0;
	 if(HAL_GPIO_ReadPin(ds1302.GPIO_DATA,ds1302.GPIO_Pin_DATA) == 1) {
		  data = (data >> 1) | 0x80;
	 }else {
		  data = (data >> 1);
	 }
   for(j = 0;j<7;j++) {
		  HAL_GPIO_WritePin(ds1302.GPIO_CLK,ds1302.GPIO_Pin_CLK,GPIO_PIN_SET);
      delay_us(2);
      HAL_GPIO_WritePin(ds1302.GPIO_CLK, ds1302.GPIO_Pin_CLK, GPIO_PIN_RESET);
      delay_us(2);		
		  if(HAL_GPIO_ReadPin(ds1302.GPIO_DATA,ds1302.GPIO_Pin_DATA) == 1) {
		  data = (data >> 1) | 0x80;
	    }else {
		  data = (data >> 1);
	    }
	 } 
	 HAL_GPIO_WritePin(ds1302.GPIO_RESET, ds1302.GPIO_Pin_RESET, GPIO_PIN_RESET);
   delay_us(2);
	 
	 return data;
}

void DS1302_SetTime_HMS(uint8_t hour, uint8_t min, uint8_t sec) {
    DS1302_WriteByte(0x8E, 0x00);                   
    DS1302_WriteByte(0x80, DecToBcd(sec) & 0x7F);   
    DS1302_WriteByte(0x82, DecToBcd(min));         
    DS1302_WriteByte(0x84, DecToBcd(hour) & 0x3F);  
    DS1302_WriteByte(0x8E, 0x80);             
}

void DS1302_GetTime_HMS(uint8_t *hour, uint8_t *min, uint8_t *sec) {
    uint8_t raw_sec  = DS1302_ReadByte(0x81);
    uint8_t raw_min  = DS1302_ReadByte(0x83);
    uint8_t raw_hour = DS1302_ReadByte(0x85);

    *sec  = BcdToDec(raw_sec & 0x7F);  // Lo?i b? bit CH ? v? trí s? 7
    *min  = BcdToDec(raw_min & 0x7F);  // Lo?i b? bit 7 du th?a
    *hour = BcdToDec(raw_hour & 0x3F); // L?y 6 bit giá tr? cho ch? d? 24h
}

