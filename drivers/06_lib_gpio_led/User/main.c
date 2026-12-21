#include "stm32f4xx.h"
#include "bsp_led.h"

void Delay(uint32_t count)
{
	for(;count!=0;count--);
}

int main(void)
{
	LED_GPIO_Config();
  while(1)
	{
		GPIO_ResetBits(GPIOF,GPIO_Pin_6);
		Delay(0xffffff);
		GPIO_SetBits(GPIOF,GPIO_Pin_6);
		
		GPIO_ResetBits(GPIOF,GPIO_Pin_7);
		Delay(0xffffff);
		GPIO_SetBits(GPIOF,GPIO_Pin_7);
		
		GPIO_ResetBits(GPIOF,GPIO_Pin_8);
		Delay(0xffffff);
		GPIO_SetBits(GPIOF,GPIO_Pin_8);
		
		GPIO_ResetBits(GPIOF,GPIO_Pin_6);
		GPIO_ResetBits(GPIOF,GPIO_Pin_7);
		Delay(0xffffff);
		GPIO_SetBits(GPIOF,GPIO_Pin_6);
		GPIO_SetBits(GPIOF,GPIO_Pin_7);
		
		GPIO_ResetBits(GPIOF,GPIO_Pin_7);
		GPIO_ResetBits(GPIOF,GPIO_Pin_8);
		Delay(0xffffff);
		GPIO_SetBits(GPIOF,GPIO_Pin_7);
		GPIO_SetBits(GPIOF,GPIO_Pin_8);
		
		GPIO_ResetBits(GPIOF,GPIO_Pin_6);
		GPIO_ResetBits(GPIOF,GPIO_Pin_8);
		Delay(0xffffff);
		GPIO_SetBits(GPIOF,GPIO_Pin_6);
		GPIO_SetBits(GPIOF,GPIO_Pin_8);
		
		GPIO_ResetBits(GPIOF,GPIO_Pin_6);
		GPIO_ResetBits(GPIOF,GPIO_Pin_7);
		GPIO_ResetBits(GPIOF,GPIO_Pin_8);
		Delay(0xffffff);
		GPIO_SetBits(GPIOF,GPIO_Pin_6);
		GPIO_SetBits(GPIOF,GPIO_Pin_7);
		GPIO_SetBits(GPIOF,GPIO_Pin_8);
	}
}

