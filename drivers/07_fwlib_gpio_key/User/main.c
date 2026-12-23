#include "stm32f4xx.h" //STM32F4 标准外设库总头文件，提供 GPIO_TypeDef、GPIO_Pin_0、RCC_AHB1Periph_GPIOA、uint32_t 等类型和宏。
#include "./led/bsp_led.h" //LED 模块头文件，里面有 LED_GPIO_Config()、LED1_TOGGLE、LED2_TOGGLE 等声明或宏。
#include "bsp_key.h" //按键模块头文件，里面有 KEY_GPIO_Config()、KEY_SCan()、KEY_ON、KEY_OFF。

void Delay(__IO u32 nCount); 


int main(void)
{
	/* LED 端口初始化 */
	LED_GPIO_Config();

	KEY_GPIO_Config();
	//按键扫描
	
	while(1)
	{
		if(KEY_SCan(KEY1_GPIO_PORT,KEY1_PIN) == KEY_ON)
		{
			LED1_TOGGLE;
		}
		
		if(KEY_SCan(KEY2_GPIO_PORT,KEY2_PIN) == KEY_ON)
		{
			LED2_TOGGLE;
		}
	}
}

void Delay(__IO uint32_t nCount)	 //简单的延时函数
{
	for(; nCount != 0; nCount--);
}
