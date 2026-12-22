# 07_fwlib_key_led（标准库按键控制 LED 翻转）

## 实验目标
- 掌握按键输入的 GPIO 配置方法（输入模式、上下拉配置）。
- 掌握通过 `GPIO_ReadInputDataBit()` 读取引脚电平实现按键检测。
- 理解按键扫描中的"按下检测 + 等待松手"消抖思路。
- 理解 BSP 模块化设计：把按键模块、LED 模块分别封装成 `bsp_key.c/.h`、`bsp_led.c/.h`。
- 掌握用宏（`LEDx_TOGGLE`）封装"翻转 LED"操作的工程技巧。
- 实现"按一下按键，对应 LED 翻转一次"的交互效果。

## 硬件连接
- 按键 KEY1：PA0
- 按键 KEY2：PC13
- LED 1：由 `bsp_led.h` 中 `LED1_TOGGLE` 宏定义（通常为 PF6 一类引脚）
- LED 2：由 `bsp_led.h` 中 `LED2_TOGGLE` 宏定义（通常为 PF7 一类引脚）
- 按键电平逻辑：按下时读到高电平（`KEY_ON`），松开时读到低电平（`KEY_OFF`）
- 状态：已实测按键可正常触发 LED 翻转。

## 核心代码解析

### 1. main.c —— 主程序
```c
#include "stm32f4xx.h"
#include "./led/bsp_led.h"
#include "bsp_key.h"

int main(void)
{
    LED_GPIO_Config();
    KEY_GPIO_Config();

    while(1)
    {
        if(KEY_SCan(GPIOA, GPIO_Pin_0) == KEY_ON)
        {
            LED1_TOGGLE;
        }
        if(KEY_SCan(GPIOC, GPIO_Pin_13) == KEY_ON)
        {
            LED2_TOGGLE;
        }
    }
}
```

- 主程序结构清晰：**先初始化外设 → 再进入主循环轮询**。
- `LED_GPIO_Config()` 初始化两个 LED 引脚为输出模式。
- `KEY_GPIO_Config()` 初始化两个按键引脚为输入模式。
- 主循环中调用 `KEY_SCan()` 扫描 PA0 与 PC13：
  - 若 PA0 检测到按键按下，执行 `LED1_TOGGLE` 翻转 LED1。
  - 若 PC13 检测到按键按下，执行 `LED2_TOGGLE` 翻转 LED2。
- 采用**轮询方式**而非中断方式：CPU 不断读取按键引脚电平，适合简单场景。

### 2. bsp_key.c —— 按键初始化
```c
void KEY_GPIO_Config(void)
{
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOA | RCC_AHB1Periph_GPIOC, ENABLE);

    GPIO_InitTypeDef GPIO_InitStruct;
    GPIO_InitStruct.GPIO_Pin   = GPIO_Pin_0;
    GPIO_InitStruct.GPIO_Mode  = GPIO_Mode_IN;
    GPIO_InitStruct.GPIO_PuPd  = GPIO_PuPd_NOPULL;
    GPIO_Init(GPIOA, &GPIO_InitStruct);

    GPIO_InitStruct.GPIO_Pin   = GPIO_Pin_13;
    GPIO_InitStruct.GPIO_Mode  = GPIO_Mode_IN;
    GPIO_InitStruct.GPIO_PuPd  = GPIO_PuPd_NOPULL;
    GPIO_Init(GPIOC, &GPIO_InitStruct);
}
```

- 通过 `RCC_AHB1PeriphClockCmd()` 同时使能 GPIOA 与 GPIOC 时钟。
- 将 PA0 与 PC13 配置为**输入模式**（`GPIO_Mode_IN`）。
- `GPIO_PuPd_NOPULL` 表示不启用内部上下拉，说明按键电路本身已有外部上拉/下拉。
- 输入模式下 `GPIO_OType`、`GPIO_Speed` 无效，可省略或注释掉。

### 3. bsp_key.c —— 按键扫描函数
```c
uint8_t KEY_SCan(GPIO_TypeDef *GPIOx, uint16_t GPIO_Pin)
{
    if(GPIO_ReadInputDataBit(GPIOx, GPIO_Pin) == KEY_ON)
    {
        while(GPIO_ReadInputDataBit(GPIOx, GPIO_Pin) == KEY_ON);
        return KEY_ON;
    }
    else return KEY_OFF;
}
```

- 函数做了**端口抽象**：通过 `GPIOx` 与 `GPIO_Pin` 参数指定任意引脚，因此一个函数可同时服务 PA0 和 PC13。
- 逻辑流程：
  1. 调用 `GPIO_ReadInputDataBit()` 读取引脚当前电平。
  2. 若读到 `KEY_ON`（高电平），进入 `while` 循环**等待按键松开**。
  3. 松开后返回 `KEY_ON`，表示"检测到一次有效按键"。
  4. 若一开始就是 `KEY_OFF`，直接返回 `KEY_OFF`。
- 作用：利用"等待松手"避免按键按下期间被重复检测，实现一次按下只触发一次 LED 翻转。
- 缺陷：没有软件延时消抖，可能对机械抖动敏感，适合教学或简单场景。

### 4. bsp_key.h —— 头文件
```c
#ifndef _BSP_KEY_H
#define _BSP_KEY_H

#define KEY_ON   1
#define KEY_OFF  0

#include "stm32f4xx.h"

void KEY_GPIO_Config(void);
uint8_t KEY_SCan(GPIO_TypeDef *GPIOx, uint16_t GPIO_Pin);

#endif
```

- 用宏 `KEY_ON`/`KEY_OFF` 表达按键状态，语义清晰。
- 声明 `KEY_GPIO_Config()` 与 `KEY_SCan()`，供 `main.c` 调用。

### 5. LED 翻转宏
```c
LED1_TOGGLE;
LED2_TOGGLE;
```

- `LED1_TOGGLE`、`LED2_TOGGLE` 是 `bsp_led.h` 中定义的宏，通常实现为对指定引脚的"读当前电平并取反"操作（内部可能调用 `GPIO_ToggleBits()` 或读 `ODR` 后取反）。
- 使用宏封装翻转操作，主程序只需一行 `LED1_TOGGLE;` 即可翻转 LED，可读性高，也方便后续修改引脚。

## 主要函数说明

### `LED_GPIO_Config`
```c
void LED_GPIO_Config(void);
```
初始化 LED 引脚为推挽输出模式（具体实现见 `led/bsp_led.c`）。

### `KEY_GPIO_Config`
```c
void KEY_GPIO_Config(void);
```
使能 GPIOA/GPIOC 时钟，将 PA0、PC13 配置为无上下拉输入模式。

### `KEY_Scan`
```c
uint8_t KEY_SCan(GPIO_TypeDef *GPIOx, uint16_t GPIO_Pin);
```
- 参数：`GPIOx` 为目标端口指针，`GPIO_Pin` 为引脚掩码。
- 返回：`KEY_ON` 表示检测到有效按键（按下并松开），`KEY_OFF` 表示无按键。
- 行为：检测到按下后阻塞等待松手，然后返回 `KEY_ON`。

### `Delay`
```c
void Delay(__IO uint32_t nCount);
```
空循环延时函数，供后续扩展使用；本实验主循环中未调用。

## 注意事项
- 按键电平逻辑依赖硬件电路：本实验 `KEY_ON = 1`（高电平有效），说明按键按下时引脚为高电平，需要板级支持（如按键一端接 VCC，另一端接引脚并加下拉电阻）。若换板子需确认按键是否低电平有效。
- `GPIO_PuPd_NOPULL` 依赖外部上下拉电路，如板子未提供上拉/下拉，应改为 `GPIO_PuPd_UP` 或 `GPIO_PuPd_DOWN`，否则引脚电平浮空，读取结果不稳定。
- `KEY_SCan()` 没有软件消抖，机械按键按下/松开瞬间电平抖动可能导致误触发一次，实际项目建议加 10~20ms 延时消抖。
- 轮询方式占用 CPU，若同时需要处理其他任务，可改用外部中断（EXTI）方式。
- `LED1_TOGGLE`、`LED2_TOGGLE` 的具体引脚由 `bsp_led.h` 决定，需与硬件 LED 接线一致。
- 使用 `GPIO_ToggleBits()` 实现翻转比"读-取反-写"更安全，不会影响同端口其他引脚。

## 实验现象
- 程序运行后：
  - 按下 KEY1（PA0），LED1 翻转一次（亮变灭，或灭变亮）。
  - 按下 KEY2（PC13），LED2 翻转一次。
  - 按住按键不放时，LED 不会持续翻转；松开后再次按下才会翻转下一次。