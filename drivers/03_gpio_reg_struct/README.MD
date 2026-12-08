# 03-gpio-reg-struct-blink (使用结构体映射寄存器)

## 实验目标
- 放弃繁琐的裸指针强转，改用结构体（struct）映射寄存器地址。
- 理解 typedef struct 在硬件编程中与内存连续排布的关系。
- 掌握通过指向结构体的指针 (->) 来访问外设寄存器的语法。

## 硬件连接
- 红色 LED：PF6
- 状态：已实测成功闪烁。

## 核心寄存器操作解析

### 1. 头文件保护与标准类型
```c
#ifndef _STM32F4XX_H
#define _STM32F4XX_H
#include <stdint.h>
```
- 注意：#ifndef 和 #define 是防止头文件被重复包含的标准写法；<stdint.h> 提供了精确位宽的类型（如 uint32_t）。

### 2. 使用结构体映射 GPIO 外设
```c
typedef struct
{
    uint32_t MODER;
    uint32_t OTYPER;
    uint32_t OSPEEDR;
    uint32_t PUPDR;
    uint32_t IDR;
    uint32_t ODR;
    uint16_t BSRRL;
    uint16_t BSRRH;
    uint32_t LCKR;
    uint32_t AFRL;
    uint32_t AFRH;
} GPIO_TypeDef;
```
- 芯片手册中，GPIO 的各个寄存器地址是连续排列的。
- struct 在内存中也是连续存放的。只要第一个成员 MODER 的地址对准 GPIO 基地址，后续成员自然就会依次对应后续的寄存器。
- 结构体中的 uint16_t BSRRL 和 uint16_t BSRRH 刚好拼成一个 32 位的 BSRR 寄存器，完美契合内存布局。

### 3. 结构体指针宏定义
```c
#define GPIOF ((GPIO_TypeDef*)GPIOF_BASE)
```
- 将 GPIOF 的物理基地址（0x40021400）强制转换为 GPIO_TypeDef 类型的指针。
- 这样 GPIOF 就代表了这个结构体的起始地址，可以直接操作其内部成员。

### 4. 主函数中的简洁操作
```c
RCC_AHB1ENR = (1<<5); // 使能 GPIOF 时钟
// 配置 PF6 为输出模式
GPIOF->MODER &=~ (3<<(2*6));
GPIOF->MODER |= (1<<(2*6));
// 配置 PF6 为推挽输出
GPIOF->OTYPER &=~ (1<<6);
```
- 注意：GPIOF->MODER 这种写法，本质上等同于 (*(GPIO_TypeDef*)0x40021400).MODER。它极大提高了代码的可读性，不再需要去查手册看相对偏移量，直接用寄存器名字操作即可。

### 5. 主循环与闪烁逻辑
```c
while(1)
{
    GPIOF->ODR &=~ (1<<6); // 输出低电平
    Delay(0x0fffff);
    GPIOF->ODR |= (1<<6);  // 输出高电平
    Delay(0x0fffff);
}
```
- while(1) 保证了程序不会跑飞，单片机会死循环执行里面的代码。
在循环中周期性翻转 PF6 的电平（GPIOF->ODR），实现闪烁。

## 实验现象
- 将程序编译并烧录至开发板，LED 红灯按照固定的频率不断闪烁。