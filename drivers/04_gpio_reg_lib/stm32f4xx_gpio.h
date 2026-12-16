#ifndef _STM32F4XX_GPIO_H
#define _STM32F4XX_GPIO_H

#include "stm32f4xx.h" //头文件里定义了 `GPIO_TypeDef` 寄存器结构体、GPIO 端口基地址、RCC 寄存器等底层映射。GPIO 驱动依赖这些底层定义

/* GPIO引脚定义 引脚掩码宏 */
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
	GPIO_Mode_IN  = 0x00, // 输入模式
	GPIO_Mode_OUT = 0x01, // 输出模式
	GPIO_Mode_AF  = 0x02, // 复用功能模式
	GPIO_Mode_AN  = 0x03  // 模拟模式
}GPIOMode_TypeDef;  // 用枚举类型定义 GPIO 的 4 种工作模式，数值和 MODER 寄存器的 2 位编码完全对应 

typedef enum
{
	GPIO_PuPd_NOPULL = 0x00,
	GPIO_PuPd_UP = 0x01,
	GPIO_PuPd_DOWN = 0x02 
}GPIOPuPd_TypeDef;
typedef enum
{
	GPIO_OType_PP  = 0x00, // pushpull 推挽
	GPIO_OType_OD = 0x01 // open 开漏 
}GPIOOType_TypeDef;

typedef enum
{
	GPIO_Speed_2MHz  = 0x00, 
	GPIO_Speed_25MHz = 0x01, 
	GPIO_Speed_50MHz  = 0x02, 
	GPIO_Speed_100MHz  = 0x03
}GPIOSpeed_TypeDef;

// 定义GPIO的初始化结构体
typedef struct
{
	uint16_t GPIO_Pin;
	GPIOMode_TypeDef GPIO_Mode; // 配置模式(输入输出)
	GPIOPuPd_TypeDef GPIO_PuPd; // 端口上拉下拉
	GPIOOType_TypeDef GPIO_OType; // 端口输出类型(推挽开漏)
	GPIOSpeed_TypeDef GPIO_Speed; // 端口输出速度
}GPIO_InitTypeDef;

// 声明两个电平操作函数
void GPIO_SetBits(GPIO_TypeDef * GPIOx , uint16_t GPIO_Pin); // 设置GPIO引脚为高电平
void GPIO_ResetBits(GPIO_TypeDef * GPIOx,uint16_t GPIO_Pin); // 设置GPIO引脚为低电平
// 参数 `GPIOx`：`GPIO_TypeDef` 结构体指针，传入 `GPIOA`/`GPIOF` 等端口基地址，实现一套函数兼容所有 GPIO 端口。
// 参数 `GPIO_Pin`：引脚掩码，即上面定义的 `GPIO_Pin_x` 宏，指定要操作的引脚。
void GPIO_Init(GPIO_TypeDef* GPIOx, GPIO_InitTypeDef* GPIO_InitStruct);

#endif //_STM32F4XX_GPIO_H 