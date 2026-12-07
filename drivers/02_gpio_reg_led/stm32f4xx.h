#ifndef _STM32F4XX_H
#define _STM32F4XX_H

/* 用来放寄存器映射相关代码 */

#define GPIOF_BASE			((unsigned int)0x40021400) // GPIOF端口基地址
#define RCC_BASE			((unsigned int)0x40023800) // RCC寄存器基地址
	
#define GPIOF_MODER			*(unsigned int*)(GPIOF_BASE+0x00) // GPIOF端口模式寄存器
#define GPIOF_OTYPER		*(unsigned int*)(GPIOF_BASE+0x04) // GPIOF端口输出类型寄存器
#define GPIOF_ODR			*(unsigned int*)(GPIOF_BASE+0x14) // GPIOF端口输出数据寄存器

#define RCC_AHB1ENR			*(unsigned int*)(RCC_BASE+0x30) // RCC AHB1外设时钟使能寄存器
	
#endif 