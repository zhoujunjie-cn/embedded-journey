#include "stm32f4xx.h"
#include "stm32f4xx_gpio.h" /* 包含头文件，头文件中包含了寄存器映射相关代码和GPIO的函数声明 */

void Delay(unsigned int count) /* 延时函数 */
{
	for(;count!=0;count--); // 空循环
}	
int main(void)
{
	RCC_AHB1ENR = (1<<5);// 使能GPIOF的时钟
	
//	//GPIOF->MODER就是直接操作MODER寄存器
//	GPIOF->MODER &=~(3<<(2*6)); // 清除GPIOF的第6个引脚的模式位
//	GPIOF->MODER |=(1<<(2*6)); 	// 设置GPIOF的第6个引脚为输出模式
	
	GPIOF->OTYPER &=~(1<<6); 	// 设置GPIOF的第6个引脚为推挽输出
	
	GPIO_InitTypeDef GPIO_InitStruct;
	GPIO_InitStruct.GPIO_Pin			= GPIO_Pin_6;
	GPIO_InitStruct.GPIO_Mode			= GPIO_Mode_OUT;
	GPIO_InitStruct.GPIO_PuPd			= GPIO_PuPd_UP;
	GPIO_InitStruct.GPIO_OType		= GPIO_OType_PP;
	GPIO_InitStruct.GPIO_Speed		= GPIO_Speed_2MHz;
	GPIO_Init(GPIOF, &GPIO_InitStruct);
		
	GPIOF->ODR |=(1<<6); 		// 设置GPIOF的第6个引脚为高电平
	
	while(1)
	{
		//GPIOF->ODR &=~(1<<6); // 设置GPIOF的第6个引脚为低电平
		GPIO_ResetBits(GPIOF,GPIO_Pin_6);
		Delay(0x0fffff);
		//GPIOF->ODR |=(1<<6);  // 设置GPIOF的第6个引脚为高电平
		GPIO_SetBits(GPIOF,GPIO_Pin_6);
		Delay(0x0fffff);
	}
}

void SystemInit(void)
{
	/* 函数体为空，为了骗过编译器报错 */
}