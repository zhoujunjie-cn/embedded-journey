# 04-gpio-reg-lib（自定义寄存器映射 + GPIO 驱动）

## 实验目标
- 放弃繁琐的裸指针强转，改用结构体（struct）映射寄存器地址。
- 理解 `typedef struct` 在硬件编程中与内存连续排布的关系。
- 掌握通过指向结构体的指针 `->` 来访问外设寄存器的语法。
- 掌握基于自定义 GPIO 驱动的初始化与电平控制方法。
- 实现 PF6 引脚周期性翻转，驱动 LED 闪烁。

## 硬件连接
- 红色 LED：PF6
- 状态：已实测成功闪烁。

## 核心寄存器操作解析

### 1. 头文件保护与类型定义
```c
#ifndef _STM32F4XX_H
#define _STM32F4XX_H

typedef unsigned int        uint32_t;
typedef unsigned short int  uint16_t;
```

- `#ifndef` 和 `#define` 用于防止头文件被重复包含。
- 当前工程使用自定义 `uint32_t`、`uint16_t` 类型定义，`<stdint.h>` 已被注释。
- 实际工程中建议启用 `<stdint.h>`，使用标准精确位宽类型。

### 2. 使用结构体映射 GPIO 外设
```c
typedef struct
{
    uint32_t MODER;   // 模式寄存器
    uint32_t OTYPER;  // 输出类型寄存器
    uint32_t OSPEEDR; // 输出速度寄存器
    uint32_t PUPDR;   // 上拉/下拉寄存器
    uint32_t IDR;     // 输入数据寄存器
    uint32_t ODR;     // 输出数据寄存器
    uint16_t BSRRL;   // 置位寄存器低 16 位
    uint16_t BSRRH;   // 置位寄存器高 16 位
    uint32_t LCKR;    // 锁定寄存器
    uint32_t AFRL;    // 复用功能低寄存器
    uint32_t AFRH;    // 复用功能高寄存器
} GPIO_TypeDef;
```

- 芯片手册中，GPIO 各寄存器地址按固定偏移连续排列。
- `struct` 在内存中也是连续存放的，只要第一个成员 `MODER` 的地址对准 GPIO 基地址，后续成员就会依次对应后续寄存器。
- 结构体中的 `uint16_t BSRRL` 和 `uint16_t BSRRH` 刚好拼成一个 32 位的 `BSRR` 寄存器，契合内存布局。

### 3. 结构体指针宏定义
```c
#define GPIOF_BASE  ((unsigned int)0x40021400)
#define GPIOF       ((GPIO_TypeDef*)GPIOF_BASE)
```

- 将 GPIOF 的物理基地址 `0x40021400` 强制转换为 `GPIO_TypeDef` 类型的指针。
- 这样 `GPIOF` 就代表该结构体的起始地址，可以直接通过 `GPIOF->MODER`、`GPIOF->ODR` 等方式访问寄存器。
- `GPIOF->MODER` 本质上等同于 `(*(GPIO_TypeDef*)0x40021400).MODER`，但可读性更高。

### 4. 外设时钟使能
```c
RCC_AHB1ENR = (1 << 5); // 使能 GPIOF 时钟
```

- STM32F4 中 GPIOF 时钟使能位位于 `RCC_AHB1ENR` 的 bit5。
- 当前代码直接赋值，建议实际工程中改为 `|=`，避免清除其他外设时钟使能位。

### 5. GPIO 初始化
```c
GPIO_InitTypeDef GPIO_InitStruct;
GPIO_InitStruct.GPIO_Pin   = GPIO_Pin_6;
GPIO_InitStruct.GPIO_Mode  = GPIO_Mode_OUT;
GPIO_InitStruct.GPIO_PuPd  = GPIO_PuPd_UP;
GPIO_InitStruct.GPIO_OType = GPIO_OType_PP;
GPIO_InitStruct.GPIO_Speed = GPIO_Speed_2MHz;
GPIO_Init(GPIOF, &GPIO_InitStruct);
```

- `GPIO_Init()` 根据结构体参数配置 PF6：
  - `MODER`：配置为输出模式
  - `PUPDR`：配置为上拉
  - `OSPEEDR`：配置输出速度
  - `OTYPER`：配置为推挽输出
- 初始化后 PF6 可作为普通 GPIO 输出使用。

### 6. GPIO 电平操作函数
```c
void GPIO_SetBits(GPIO_TypeDef *GPIOx, uint16_t GPIO_Pin)
{
    GPIOx->BSRRL = GPIO_Pin;
}

void GPIO_ResetBits(GPIO_TypeDef *GPIOx, uint16_t GPIO_Pin)
{
    GPIOx->BSRRH = GPIO_Pin;
}
```

- `GPIO_SetBits()` 写 `BSRRL`，将对应引脚置为高电平。
- `GPIO_ResetBits()` 写 `BSRRH`，将对应引脚置为低电平。
- 使用 `BSRRL/BSRRH` 操作电平，比直接读改写 `ODR` 更安全，不会影响同端口其他引脚。

### 7. 主循环与闪烁逻辑
```c
while(1)
{
    GPIO_ResetBits(GPIOF, GPIO_Pin_6);
    Delay(0x0fffff);

    GPIO_SetBits(GPIOF, GPIO_Pin_6);
    Delay(0x0fffff);
}
```

- `while(1)` 保证程序死循环执行。
- 循环中交替调用 `GPIO_ResetBits()` 和 `GPIO_SetBits()`，周期性翻转 PF6 电平。
- `Delay()` 使用空循环实现，延时时间受编译优化和系统时钟影响，不保证精确。

## 主要函数说明

### `GPIO_Init`
```c
void GPIO_Init(GPIO_TypeDef* GPIOx, GPIO_InitTypeDef* GPIO_InitStruct);
```
根据 `GPIO_InitStruct` 配置指定 GPIO 端口的引脚模式、上下拉、输出速度和输出类型。

### `GPIO_SetBits`
```c
void GPIO_SetBits(GPIO_TypeDef *GPIOx, uint16_t GPIO_Pin);
```
将指定 GPIO 引脚置为高电平。

### `GPIO_ResetBits`
```c
void GPIO_ResetBits(GPIO_TypeDef *GPIOx, uint16_t GPIO_Pin);
```
将指定 GPIO 引脚置为低电平。

## 注意事项
- `RCC_AHB1ENR = (1 << 5);` 会覆盖寄存器原值，建议改为 `RCC_AHB1ENR |= (1 << 5);`。
- `Delay()` 为空循环延时，建议后续使用 SysTick 或定时器实现精确延时。
- `SystemInit()` 为空实现，系统时钟未额外配置，程序使用复位后的默认时钟。
- 外设寄存器访问建议使用 `volatile` 修饰，防止编译器优化。
- `main.c` 中手动配置 `GPIOF->OTYPER` 与 `GPIO_Init()` 中配置输出类型存在重复，可保留一种方式。
- 当前代码未包含完整芯片头文件，类型定义为自定义实现，实际工程建议使用标准库或 CMSIS 头文件。

## 实验现象
- 将程序编译并烧录至开发板，LED 红灯按照固定频率不断闪烁。