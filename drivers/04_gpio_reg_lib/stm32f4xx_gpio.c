#include "stm32f4xx_gpio.h"

void GPIO_SstBits(GPIO_TypeDef * GPIOx,uint16_t GPIO_Pin)
{
	GPIOx->BSRRL = GPIO_Pin;
}