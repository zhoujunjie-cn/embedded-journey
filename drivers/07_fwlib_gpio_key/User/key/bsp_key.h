#ifndef _BSP_KEY_H
#define _BSP_KEY_H

#define KEY1_GPIO_CLK		RCC_AHB1Periph_GPIOA
#define KEY2_GPIO_CLK		RCC_AHB1Periph_GPIOC

#define KEY1_PIN	GPIO_Pin_0
#define KEY2_PIN	GPIO_Pin_13

#define KEY1_GPIO_PORT	GPIOA
#define KEY2_GPIO_PORT	GPIOC 

#define KEY_ON		1
#define KEY_OFF		0	//按键按下为高电平

#include "stm32f4xx.h"

void KEY_GPIO_Config(void);
uint8_t KEY_SCan(GPIO_TypeDef *GPIOx,uint16_t GPIO_Pin);


#endif //_BSP_KEY_H

