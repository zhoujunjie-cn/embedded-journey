#ifndef _BSP_KEY_H
#define _BSP_KEY_H
#define KEY_ON		1
#define KEY_OFF		0

#include "stm32f4xx.h"

void KEY_GPIO_Config(void);
uint8_t KEY_SCan(GPIO_TypeDef *GPIOx,uint16_t GPIO_Pin);


#endif //_BSP_KEY_H

