#ifndef _STM32F4XX_H /* 防止重复包含 */
#define _STM32F4XX_H /* 防止重复包含 */

#include <stdint.h>

/* 用来放寄存器映射相关代码 */
// 定义外设基地址
#define GPIOF_BASE			((unsigned int )0x40021400) /* GPIOF的基地址 */
#define RCC_BASE			((unsigned int )0x40023800) /* RCC的基地址 */
	
// 单独定义寄存器地址宏 原理：基地址 + 偏移，强转成指针再解引用，直接读写寄存器
#define GPIOF_MODER			(*(unsigned int*)(GPIOF_BASE+0X00)) /* GPIOF的模式寄存器 */
#define GPIOF_OTYPER		(*(unsigned int*)(GPIOF_BASE+0X04)) /* GPIOF的输出类型寄存器 */
#define GPIOF_ODR			(*(unsigned int*)(GPIOF_BASE+0X14)) /* GPIOF的输出数据寄存器 */

#define RCC_AHB1ENR			(*(unsigned int*)(RCC_BASE+0x30)) /* RCC的AHB1外设时钟使能寄存器 */
// RCC_AHB1ENR是 AHB1 时钟使能寄存器：GPIO 外设默认时钟关闭，写这个寄存器打开对应端口时钟，GPIO 才能正常工作。

/* 外设寄存器结构体定义 */

//typedef unsigned int 			uint32_t;
//typedef unsigned short int 	uint16_t;

//地址映射
typedef struct
{
  uint32_t MODER;    // 模式寄存器：输入/输出/复用/模拟
  uint32_t OTYPER;   // 输出类型：推挽 / 开漏
  uint32_t OSPEEDR;  // 输出速度
  uint32_t PUPDR;    // 上拉/下拉配置
  uint32_t IDR;      // 输入数据寄存器，读引脚电平
  uint32_t ODR;      // 输出数据寄存器，写引脚电平
  uint16_t BSRRL;    // 置位寄存器低16位
  uint16_t BSRRH;    // 置位寄存器高16位
  uint32_t LCKR;     // 锁定寄存器，锁定引脚配置
  uint32_t AFRL;     // 复用功能低寄存器
  uint32_t AFRH;     // 复用功能高寄存器
} GPIO_TypeDef; /* GPIO寄存器结构体 */
//结构体首地址 = 外设基地址 每个成员自动按偏移对应一个寄存器


#define GPIOF	((GPIO_TypeDef*)GPIOF_BASE) /* GPIOF就是一个结构体指针，指向GPIOF的基地址 把GPIOF_BASE强制转换成GPIO_TypeDef*结构体指针。 */


#endif