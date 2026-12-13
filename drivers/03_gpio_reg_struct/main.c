#include "stm32f4xx.h"

void Delay(unsigned int count) /* 延时函数 */
{
	for(;count!=0;count--); // 空循环
}	
int main(void)
{
	RCC_AHB1ENR = (1<<5);// 使能GPIOF的时钟
	
	/* GPIOF->MODER就是(*GPIOF).MODER,GPIO就是((GPIO_TypeDef*)GPIOF_BASE)
	GPIOF->MODER就是(*((GPIO_TypeDef*)GPIOF_BASE)).MODER,等于访问MODER地址的寄存器 
	等价于直接操作对应寄存器*/
	// MODER 是 GPIO 模式寄存器，每个引脚占用 2 个 bit
	GPIOF->MODER &=~(3<<(2*6)); // 清除GPIOF的第6个引脚的模式位
	GPIOF->MODER |=(1<<(2*6)); // 设置GPIOF的第6个引脚为输出模式
	
	// OTYPER是输出类型寄存器，每个引脚占用 1 个 bit
	// 置 0：推挽输出，可直接输出高低电平，驱动能力强，普通 LED 都用这种模式。
	// 置 1：开漏输出，一般用于 I2C、一号线等通信场景。
 	// 这里将 bit6 清零，设置为推挽输出。
	GPIOF->OTYPER &=~(1<<6); // 设置GPIOF的第6个引脚为推挽输出
	
	// ODR 是输出数据寄存器，每个引脚对应 1 位。将 bit6 置 1，PF6 引脚输出高电平。
	// LED 实际亮灭取决于硬件接法：若 LED 阳极接引脚、阴极接地，高电平点亮；若阴极接引脚、阳极接电源，高电平熄灭。
	GPIOF->ODR |=(1<<6); // 设置GPIOF的第6个引脚为高电平
	
	while(1) //程序死循环
	{
		GPIOF->ODR &=~(1<<6); // 设置GPIOF的第6个引脚为低电平
		Delay(0x0fffff);
		GPIOF->ODR |=(1<<6); // 设置GPIOF的第6个引脚为高电平
		Delay(0x0fffff);
	}
}

void SystemInit(void)
{
	/* 函数体为空，为了骗过编译器报错 */
}