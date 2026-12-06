#include "stm32f4xx.h"

#if 0

#include<reg51..h>

void main(void)
{
	PA0 = 0XFE;
	while(1);
}
#endif

void Delay(unsigned int count)
{
	for(;count!=0;count--);
}

int main(void)
{
	
	/* 打开GPIOF端口的时钟 */
	RCC_AHB1ENR |= (1<<5);
	
	/* 控制GPIO的方向 */
	/* GPIOF配置为输出 */
	GPIOF_MODER &=~((0x03)<<(2*6));//0x03=11左移2*6位，第11 12位为00：输入
	GPIOF_MODER |=(1<<(2*6));//第11 12位为01：通用输出
	
	GPIOF_MODER &=~((0x03)<<(2*7));
	GPIOF_MODER |=(1<<(2*7));
	
	GPIOF_MODER &=~((0x03)<<(2*8));
	GPIOF_MODER |=(1<<(2*8));
	
	/* 控制GPIOF的数据输出寄存器 */
	// 红
	/* PF6输出高电平 */ 
	GPIOF_ODR |= (1<<6);
	/* PF6输出低电平 */ 
	GPIOF_ODR &=~ (1<<6);
	
	// 绿
	/* PF7输出高电平 */ 
	GPIOF_ODR |= (1<<7);
	/* PF7输出低电平 */ 
	GPIOF_ODR &=~ (1<<7);
	
	// 蓝
	/* PF8输出高电平 */ 
	GPIOF_ODR |= (1<<8);
	/* PF8输出低电平 */ 
	GPIOF_ODR &=~ (1<<8);
	
	while(1)
	{
		GPIOF_ODR &=~ (1<<6);
		Delay(0x0ffff0);
		GPIOF_ODR |= (1<<6);
		Delay(0x0ffff0);
		
		GPIOF_ODR &=~ (1<<7);
		Delay(0x0ffff0);
		GPIOF_ODR |= (1<<7);
		Delay(0x0ffff0);
		
		GPIOF_ODR &=~ (1<<8);
		Delay(0x0ffff0);
		GPIOF_ODR |= (1<<8);
		Delay(0x0ffff0);
	}
}


void SystemInit(void)
{
	/* 函数体为空，为了骗过编译器报错 */
}