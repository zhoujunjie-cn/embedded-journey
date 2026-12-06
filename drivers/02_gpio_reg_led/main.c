#include "stm32f4xx.h"

void Delay(unsigned int count) /* 延时函数 */
{
	for(;count!=0;count--); // 空循环
}	

int main (void)
{
	/* 开GPIO端口时钟 */
	RCC_AHB1ENR |= (1<<5); // GPIOF端口时钟使能
	
	/* 配置GPIO为输出 */
	GPIOF_MODER &=~ (3<<(2*6));//清除第11 12位
	GPIOF_MODER |= (1<<(2*6));//第11 12位为01：通用输出
	
	/* 让GPIO输出0或1，ODR或BSRR寄存器 */
	while(1)
	{
		GPIOF_ODR |= (1<<6);//PF6输出高电平
		Delay(0x0fffff);//延时
		GPIOF_ODR &=~ (1<<6);//PF6输出低电平
		Delay(0x0fffff);//延时
	}
}
	
void SystemInit(void)
{
	/* 函数体为空，为了骗过编译器报错 */
}