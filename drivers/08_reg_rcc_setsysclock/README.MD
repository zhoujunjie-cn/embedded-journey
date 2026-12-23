# 08_reg_rcc_setsysclock (系统时钟配置 LED 闪烁)

## 实验目标
- 学习通过直接操作 RCC 寄存器把 STM32F4 系统时钟配置为 168MHz 的方法。
- 理解 PLL（锁相环）时钟树：HSE → PLL 输入 → VCO → SYSCLK。
- 理解 PLL 参数 M / N / P / Q 的计算关系，以及 Flash 等待周期与时钟频率的对应关系。
- 理解 HSE 启动检测与超时处理的编程模式。
- 学习把系统时钟配置封装成 BSP 模块（`bsp_clkconfig.c/.h`）的工程做法。
- 观察在更高主频下，空循环延时实现的 LED 闪烁频率变化。

## 硬件连接
- 外部高速晶振 HSE：8MHz（典型值，需与板级一致）
- 红色 LED：PF6
- 状态：已实测成功闪烁，系统主频提升至 168MHz。

## 核心代码解析

### 1. main.c —— 主程序
```c
#include "stm32f4xx.h"
#include "bsp_led.h"
#include "bsp_clkconfig.h"

int main(void)
{
    User_SetSysClock();      // 配置系统时钟为 168MHz
    LED_GPIO_Config();       // 初始化 LED 引脚

    while(1)
    {
        GPIO_ResetBits(GPIOF, GPIO_Pin_6);
        Delay(0xfffff);
        GPIO_SetBits(GPIOF, GPIO_Pin_6);
        Delay(0xfffff);
    }
}
```

- 主程序流程：**配置时钟 → 初始化外设 → 进入主循环**。
- `User_SetSysClock()` 必须在其他外设初始化**之前**调用，保证后续外设工作在正确频率。
- LED 闪烁节奏由 `Delay(0xfffff)` 决定；由于系统时钟从默认 16MHz 提升到 168MHz，同样的循环次数延时时间会明显变短，闪烁频率变快。

### 2. bsp_clkconfig.c —— 系统时钟配置

#### （1）RCC 寄存器复位
```c
RCC_DeInit();   // 复位 RCC 的所有寄存器
```

- 把 RCC 相关寄存器恢复到复位值，避免使用未知状态，保证配置可预期。
- 配置过程从"干净状态"开始，便于调试和排查。

#### （2）使能 HSE 并等待稳定
```c
__IO uint32_t StartUpCounter = 0, HSEStatus = 0;

RCC->CR |= ((uint32_t)RCC_CR_HSEON);

do
{
    HSEStatus = RCC->CR & RCC_CR_HSERDY;
    StartUpCounter++;
} while((HSEStatus == 0) && (StartUpCounter != HSE_STARTUP_TIMEOUT));

if ((RCC->CR & RCC_CR_HSERDY) != RESET)
    HSEStatus = (uint32_t)0x01;
else
    HSEStatus = (uint32_t)0x00;
```

- `RCC_CR_HSEON` 置位使能外部高速晶振 HSE。
- 通过轮询 `HSERDY` 位等待 HSE 稳定，同时用 `StartUpCounter` 做**超时保护**，防止 HSE 起不来时程序死等。
- 加入 `__IO`（`volatile`）修饰，防止编译器优化掉对寄存器的轮询。
- 最终用 `HSEStatus` 标记 HSE 是否启动成功。

#### （3）配置 PWR 与分频系数
```c
RCC->APB1ENR |= RCC_APB1ENR_PWREN;
PWR->CR |= PWR_CR_VOS;

RCC->CFGR |= RCC_CFGR_HPRE_DIV1;   // HCLK  = SYSCLK / 1
RCC->CFGR |= RCC_CFGR_PPRE2_DIV2;  // PCLK2 = HCLK / 2
RCC->CFGR |= RCC_CFGR_PPRE1_DIV4;  // PCLK1 = HCLK / 4
```

- 先使能 PWR 时钟，再设置电压调节器为 Scale 1 模式，保证高主频下供电能力。
- 设置 AHB、APB2、APB1 分频：
  - **HCLK = SYSCLK / 1** → 168MHz
  - **PCLK2 = HCLK / 2** → 84MHz（APB2 外设时钟）
  - **PCLK1 = HCLK / 4** → 42MHz（APB1 外设时钟）
- STM32F4 规定 APB1 最高 42MHz、APB2 最高 84MHz，因此必须做相应分频。

#### （4）配置主 PLL
```c
RCC->PLLCFGR = 25 | (336 << 6) | (((2 >> 1) -1) << 16) |
               (RCC_PLLCFGR_PLLSRC_HSE) | (7 << 24);
```

- 这里等价于标准库中的：
  ```c
  RCC->PLLCFGR = PLL_M | (PLL_N << 6) | (((PLL_P >> 1) -1) << 16) |
                 (RCC_PLLCFGR_PLLSRC_HSE) | (PLL_Q << 24);
  ```
- 本实验实际使用的参数（以 HSE = 25MHz 为例，或按实际板级 HSE 计算）：
  | 参数 | 值 | 寄存器位 | 含义 |
  |---|---|---|---|
  | M | 25 | `[5:0]` | 输入分频：PLL 输入 = HSE / M |
  | N | 336 | `[14:6]` | VCO 倍频：VCO = 输入 × N |
  | P | 2 | `[17:16]` | 系统时钟分频：SYSCLK = VCO / P |
  | Q | 7 | `[27:24]` | USB/SDIO 等外设分频 |
  | 时钟源 | HSE | `bit 22` | `RCC_PLLCFGR_PLLSRC_HSE`，选择 HSE 作为 PLL 输入 |

- 计算公式：
  ```text
  SYSCLK = (HSE / M) × N / P
  ```
  按上面参数代入（假设 HSE = 25MHz，板级晶振为 25MHz 时）：
  ```text
  SYSCLK = (25 / 25) × 336 / 2 = 168MHz
  ```
  > 注意：若实际板级晶振为 8MHz，需把 M 改为 8，N 改为 336，P 改为 2，才能得到 168MHz。本实验代码中的 M=25 对应 25MHz 晶振，使用时请核对硬件。

#### （5）使能 PLL 并等待稳定
```c
RCC->CR |= RCC_CR_PLLON;

while((RCC->CR & RCC_CR_PLLRDY) == 0)
{
}
```

- 置 `PLLON` 使能主 PLL。
- 轮询 `PLLRDY` 等待 PLL 锁定稳定后继续。

#### （6）配置 Flash 等待周期
```c
FLASH->ACR = FLASH_ACR_PRFTEN | FLASH_ACR_ICEN | FLASH_ACR_DCEN | FLASH_ACR_LATENCY_5WS;
```

- 设置 Flash 访问等待周期为 **5WS**（5 个等待周期），与 168MHz 主频匹配。
- 同时使能预取（`PRFTEN`）、指令缓存（`ICEN`）、数据缓存（`DCEN`）。
- **必须在切时钟之前配置 Flash 等待周期**，否则高速访问 Flash 会因时序不满足而出错。

#### （7）切换系统时钟源到 PLL
```c
RCC->CFGR &= (uint32_t)((uint32_t)~(RCC_CFGR_SW));
RCC->CFGR |= RCC_CFGR_SW_PLL;

while ((RCC->CFGR & (uint32_t)RCC_CFGR_SWS ) != RCC_CFGR_SWS_PLL);
{
}
```

- 清除 `SW` 位（系统时钟源选择位），然后写入 `SW_PLL`，选择 PLL 作为 SYSCLK。
- 轮询 `SWS` 位（系统时钟状态位）直到确认为 PLL，确保切换生效。
- 至此系统主频正式变为 168MHz。

#### （8）HSE 启动失败分支
```c
else
{ /* If HSE fails to start-up, the application will have wrong clock
     configuration. User can add here some code to deal with this error */
}
```

- 若 HSE 启动超时，本分支为空，程序会继续执行但时钟配置错误。
- 实际项目应在这里加入错误处理，例如：切回 HSI、点亮故障 LED、进入死循环等。

### 3. bsp_clkconfig.h —— 头文件
```c
#ifndef BSP_CLKCONFIG_H
#define BSP_CLKCONFIG_H

#include "stm32f4xx.h"
void User_SetSysClock(void);

#endif
```

- 仅对外暴露 `User_SetSysClock()` 一个接口，内部实现细节与寄存器操作对调用者不可见，符合 BSP 模块化思想。

## 时钟树参数速查

| 时钟 | 来源 | 频率 |
|---|---|---|
| HSE | 外部晶振 | 25MHz（本实验）/ 8MHz（常见板级） |
| HSI | 内部 RC | 16MHz |
| PLL 输入 | HSE / M | 1MHz |
| VCO | 输入 × N | 336MHz |
| SYSCLK | VCO / P | 168MHz |
| HCLK | SYSCLK / 1 | 168MHz |
| PCLK1 (APB1) | HCLK / 4 | 42MHz |
| PCLK2 (APB2) | HCLK / 2 | 84MHz |

> 参数计算：若 HSE = 25MHz、M=25、N=336、P=2，则 SYSCLK = 25/25 × 336/2 = 168MHz。若板级 HSE = 8MHz，应改为 M=8。

## 主要函数说明

### `User_SetSysClock`
```c
void User_SetSysClock(void);
```
把系统时钟从默认的 HSI 切换到 HSE + PLL，最终 SYSCLK = 168MHz，同时配置 APB1/APB2 分频与 Flash 等待周期。

### `Delay`
```c
void Delay(uint32_t count);
```
空循环延时函数，延时长度受主频与编译器优化影响，不精确。

### `LED_GPIO_Config`
```c
void LED_GPIO_Config(void);
```
初始化 LED 引脚为推挽输出模式（具体实现见 `bsp_led.c`）。

## 注意事项
- **HSE 频率必须与代码中的 M 参数匹配**：代码里 `RCC->PLLCFGR = 25 | ...`，M=25，意味着 HSE 为 25MHz。若板级为 8MHz 晶振，必须把 25 改为 8，否则得到的 SYSCLK = 8/25 × 336/2 ≈ 53.76MHz，与预期不符。
- **Flash 等待周期必须与主频对应**：168MHz 对应 5WS；若主频不同需按数据手册查表选择，否则可能出现取指错误。
- **必须先配置 Flash 等待周期再切换时钟源**：顺序错误会导致程序跑飞。
- **APB1 最高 42MHz、APB2 最高 84MHz**：分频系数要保证不超限。
- **PWR 电压调节器需设为 Scale 1**：高主频下供电不足会导致系统不稳定。
- **HSE 启动失败分支为空**：若晶振损坏或焊接不良，程序会继续以错误时钟运行，建议补充错误处理。
- `Delay()` 空循环延时在 168MHz 下比 16MHz 下快约 10 倍，若沿用原延时参数，LED 闪烁频率会显著变快。
- 时钟配置失败时可以考虑 fallback 到 HSI，保证至少程序还能运行。
- `__IO` 即 `volatile`，防止编译器优化掉寄存器轮询。

## 实验现象
- 将程序编译并烧录至开发板后，LED 红灯以固定频率闪烁。
- 相比默认 HSI 16MHz 运行时，LED 闪烁频率明显变快，说明系统时钟确实已提升至 168MHz。
- 可用示波器测 LED 引脚方波频率，或通过 GPIO 翻转 + 逻辑分析仪进一步验证时钟频率。