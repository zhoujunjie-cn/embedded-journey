# 05-fwlib-template (STM32F4 标准外设库空工程模板)

## 实验目标
- 搭建一个可编译、可下载、可运行的最小 STM32F4 标准外设库（StdPeriph）工程模板。
- 理解标准外设库工程的基本组成：启动文件、系统文件、库文件、配置头文件、中断文件、用户代码。
- 理解 `stm32f4xx_conf.h` 在标准库工程中的作用：统一管理外设头文件包含与断言宏。
- 理解 `stm32f4xx_it.c/.h` 在工程中的角色：提供 Cortex-M4 异常与中断服务函数模板。
- 为后续 GPIO、定时器、串口等外设实验提供一个干净、可复用的工程底座。

## 硬件连接
- 无外设连接。
- 程序仅执行 `while(1);` 死循环，用于验证工程能否正常编译、下载和运行。
- 状态：空工程模板，已可编译通过。

> 说明：`stm32f4xx.h`、`system_stm32f4xx.c`、启动文件、`StdPeriph_Driver` 目录通常由 ST 官方标准外设库提供，本工程直接复用，不在此展开。

## 核心文件解析

### 1. main.c —— 最小主程序
```c
#include "stm32f4xx.h"

int main(void)
{
    // 存放代码
    while(1);
}
```

- 只包含芯片总头文件 `stm32f4xx.h`。
- `main()` 内部为空循环，程序运行后停在此处。
- 作用：验证工程工具链、启动文件、链接脚本、下载流程是否正常。
- 后续实验会在此 `while(1)` 前后加入外设初始化与业务逻辑。

### 2. stm32f4xx_conf.h —— 标准库配置文件
```c
#ifndef __STM32F4xx_CONF_H
#define __STM32F4xx_CONF_H

#include "stm32f4xx_adc.h"
#include "stm32f4xx_gpio.h"
#include "stm32f4xx_rcc.h"
#include "misc.h"
/* ... 其余外设头文件 ... */
```

- 该文件被 `stm32f4xx.h` 包含，是标准外设库的**统一配置入口**。
- 通过 `#include` 决定工程中启用哪些外设驱动头文件。
- 通过宏定义区分不同 STM32F4 子系列（如 `STM32F40_41xxx`、`STM32F429_439xx` 等），按需包含对应外设头文件。
- 通过 `USE_FULL_ASSERT` 控制是否启用 `assert_param()` 参数断言：
  ```c
  #ifdef USE_FULL_ASSERT
    #define assert_param(expr) ((expr) ? (void)0 : assert_failed((uint8_t *)__FILE__, __LINE__))
    void assert_failed(uint8_t* file, uint32_t line);
  #else
    #define assert_param(expr) ((void)0)
  #endif
  ```
- 默认注释掉 `USE_FULL_ASSERT`，断言宏被替换为 `(void)0`，不产生运行开销。
- 实际工程中可按需注释掉不用的外设头文件，加快编译速度。

### 3. stm32f4xx_it.c/.h —— 中断服务函数模板
```c
void NMI_Handler(void) {}
void HardFault_Handler(void) { while (1) {} }
void MemManage_Handler(void) { while (1) {} }
void BusFault_Handler(void) { while (1) {} }
void UsageFault_Handler(void) { while (1) {} }
void SVC_Handler(void) {}
void DebugMon_Handler(void) {}
void PendSV_Handler(void) {}
void SysTick_Handler(void) {}
```

- 提供 Cortex-M4 所有系统异常的处理函数。
- `HardFault_Handler`、`MemManage_Handler`、`BusFault_Handler`、`UsageFault_Handler` 内部为 `while(1)`，一旦发生对应异常则停在此处，便于调试定位。
- 其余异常与 `SysTick_Handler` 为空实现，仅保证向量表中有对应的函数入口，避免链接时找不到符号。
- `stm32f4xx_it.h` 中声明了上述函数，并包含 `stm32f4xx.h`。
- 后续实验若需使用定时器、串口等外设中断，可在 `stm32f4xx_it.c` 末尾添加对应的 `PPP_IRQHandler()` 实现。

## 标准库工程组成说明

一个可运行的标准外设库工程通常包含以下几类文件：

| 类别 | 文件 | 作用 |
|---|---|---|
| 用户代码 | `main.c` | 业务逻辑入口 |
| 用户配置 | `stm32f4xx_conf.h` | 外设头文件与断言宏配置 |
| 中断文件 | `stm32f4xx_it.c/.h` | 异常与中断服务函数 |
| 芯片头文件 | `stm32f4xx.h` | 寄存器定义、外设结构体、基地址 |
| 系统文件 | `system_stm32f4xx.c` | `SystemInit()` 系统时钟初始化 |
| 启动文件 | `startup_stm32f4xx.s` | 向量表、复位入口、跳转到 `main` |
| 外设库 | `StdPeriph_Driver/*.c` | 各外设驱动实现 |
| CMSIS | `core_cm4.h` 等 | Cortex-M4 内核寄存器与内联函数 |

启动文件在复位后依次完成：初始化栈指针 → 调用 `SystemInit()` → 调用 `__main` → 进入 `main()`。

## 主要函数说明

### `main`
```c
int main(void);
```
用户程序入口，当前为空循环占位。

### 异常处理函数
```c
void NMI_Handler(void);
void HardFault_Handler(void);
void MemManage_Handler(void);
void BusFault_Handler(void);
void UsageFault_Handler(void);
void SVC_Handler(void);
void DebugMon_Handler(void);
void PendSV_Handler(void);
void SysTick_Handler(void);
```
Cortex-M4 异常服务函数模板，由启动文件向量表引用。

## 注意事项
- 编译前需在工程宏定义中指定芯片型号宏，例如 `STM32F40_41xxx`、`STM32F429_439xx` 等，`stm32f4xx_conf.h` 会根据该宏包含对应外设头文件。
- 需正确配置头文件搜索路径，包含标准库 `inc` 目录与 CMSIS 目录。
- 需正确配置链接脚本（分散加载文件），指定 Flash 与 RAM 地址范围。
- `stm32f4xx_conf.h` 中包含大量外设头文件，若某些外设未使用，可注释掉以缩短编译时间。
- `USE_FULL_ASSERT` 默认关闭，调试阶段可打开以启用参数检查。
- `SystemInit()` 由启动文件调用，通常由 `system_stm32f4xx.c` 提供实现，负责配置系统时钟。
- 本工程为空模板，运行后无任何可见现象，仅用于验证工程骨架是否正常。

## 实验现象
- 将工程编译并烧录至开发板后，程序停在 `main()` 的 `while(1);` 处，无外设动作。
- 工程可正常编译、下载、运行，证明标准库工程骨架搭建成功，可作为后续外设实验的基础模板。