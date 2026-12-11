#ifndef _STM32F4XX_GPIO_H
#define _STM32F4XX_GPIO_H

#include "stm32f4xx.h"

/* GPIO引脚定义 */
#define GPIO_Pin_0	((uint16_t)(1<<0))
#define GPIO_Pin_1	((uint16_t)(1<<1))
#define GPIO_Pin_2	((uint16_t)(1<<2))
#define GPIO_Pin_3	((uint16_t)(1<<3))
#define GPIO_Pin_4	((uint16_t)(1<<4))
#define GPIO_Pin_5	((uint16_t)(1<<5))
#define GPIO_Pin_6	((uint16_t)(1<<6))
#define GPIO_Pin_7	((uint16_t)(1<<7))
#define GPIO_Pin_8	((uint16_t)(1<<8))
#define GPIO_Pin_9	((uint16_t)(1<<9))
#define GPIO_Pin_10	((uint16_t)(1<<10))
#define GPIO_Pin_11	((uint16_t)(1<<11))
#define GPIO_Pin_12	((uint16_t)(1<<12))
#define GPIO_Pin_13	((uint16_t)(1<<13))
#define GPIO_Pin_14	((uint16_t)(1<<14))
#define GPIO_Pin_15	((uint16_t)(1<<15))
#define GPIO_Pin_All	((uint16_t)(0xffff))

typedef enum
{
	GPIO_Mode_IN = 0x00,
	GPIO_Mode_OUT = 0x01,
	GPIO_Mode_AF = 0x02,
	GPIO_Mode_AN = 0x03
}GPIOMode_TypeDef;

// 定义GPIO的初始化结构体
typedef struct
{
	uint32_t MODER; // 配置输入输出
	uint32_t PUPDR; // 端口上拉下拉
	uint32_t OTYPER; // 端口输出类型
	uint32_t OSPEEDR; // 端口输出速度
}GPIO_InitTypeDef;

void GPIO_SetBits(GPIO_TypeDef * GPIOx , uint16_t GPIO_Pin); // 设置GPIO引脚为高电平
void GPIO_ResetBits(GPIO_TypeDef * GPIOx,uint16_t GPIO_Pin); // 设置GPIO引脚为低电平

	
#endif //_STM32F4XX_GPIO_H 