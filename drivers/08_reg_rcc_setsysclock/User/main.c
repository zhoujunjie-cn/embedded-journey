#include "stm32f4xx.h"
#include "bsp_led.h"
#include "bsp_clkconfig.h"
void Delay(uint32_t count)
{
	for(;count!=0;count--);
}

int main(void)
{
	User_SetSysClock();
	
	LED_GPIO_Config();
  while(1)
	{
		GPIO_ResetBits(GPIOF,GPIO_Pin_6);
		Delay(0xfffff);
		GPIO_SetBits(GPIOF,GPIO_Pin_6);
		Delay(0xfffff);
		
	}
}

