# 06-lib-gpio-led (BSP 板级支持包封装 LED 驱动)

## 实验目标
- 理解 BSP（Board Support Package，板级支持包）的工程思想：把与具体开发板相关的初始化代码封装成独立模块。
- 掌握把 GPIO 初始化从 `main.c` 中抽离到 `bsp_led.c` / `bsp_led.h` 的封装方式。
- 掌握多引脚同时初始化与独立控制的写法（`GPIO_Pin_6 | GPIO_Pin_7 | GPIO_Pin_8`）。
- 理解使用标准库风格接口（`RCC_AHB1PeriphClockCmd`、`GPIO_Init`）完成外设配置的方法。
- 通过三路 LED 的多种组合点亮，实现流水灯/组合花样显示效果。

## 硬件连接
- 红色 LED 1：PF6
- 红色 LED 2：PF7
- 红色 LED 3：PF8
- 状态：已实测成功闪烁 / 组合点亮。

## 核心代码解析

### 1. BSP 层封装思想
```c
// bsp_led.c
#include "bsp_led.h"

void LED_GPIO_Config(void)
{
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOF, ENABLE);

    GPIO_InitTypeDef GPIO_InitStruct;
    GPIO_InitStruct.GPIO_Pin   = GPIO_Pin_6 | GPIO_Pin_7 | GPIO_Pin_8;
    GPIO_InitStruct.GPIO_Mode  = GPIO_Mode_OUT;
    GPIO_InitStruct.GPIO_OType = GPIO_OType_PP;
    GPIO_InitStruct.GPIO_Speed = GPIO_Low_Speed;
    GPIO_InitStruct.GPIO_PuPd  = GPIO_PuPd_UP;

    GPIO_Init(GPIOF, &GPIO_InitStruct);
}
```

- `bsp` 是 **Board Support Package** 的缩写，即板级支持包。
- 把“这块开发板上 LED 接在哪个引脚、怎么配置”这类板级细节全部封装在 `bsp_led.c` 中。
- `main.c` 只需要调用一次 `LED_GPIO_Config()`，不必关心底层寄存器细节。
- 好处：
  - 主程序更简洁，聚焦业务逻辑（灯效）。
  - 换一块板子时，只需修改 `bsp_led.c`，`main.c` 基本不用动。
  - 便于复用和模块化。

### 2. 使能 GPIOF 时钟
```c
RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOF, ENABLE);
```

- 使用标准库风格的时钟使能接口，比直接写 `RCC_AHB1ENR |= (1 << 5);` 可读性更好。
- 本质仍然是向 `RCC_AHB1ENR` 的 GPIOF 使能位（bit5）写 1。

### 3. 多引脚初始化
```c
GPIO_InitStruct.GPIO_Pin = GPIO_Pin_6 | GPIO_Pin_7 | GPIO_Pin_8;
```

- 使用按位或把多个引脚掩码合并。
- `GPIO_Init()` 内部会遍历 0~15 号引脚，逐位判断 `GPIO_Pin` 的掩码，只要对应的位为 1，就会对该引脚做初始化配置。
- 因此一次 `GPIO_Init()` 调用即可同时初始化 PF6、PF7、PF8。

### 4. GPIO 配置参数
| 参数 | 取值 | 含义 |
|---|---|---|
| `GPIO_Pin` | `GPIO_Pin_6 \| GPIO_Pin_7 \| GPIO_Pin_8` | 同时配置 PF6、PF7、PF8 |
| `GPIO_Mode` | `GPIO_Mode_OUT` | 输出模式 |
| `GPIO_OType` | `GPIO_OType_PP` | 推挽输出 |
| `GPIO_Speed` | `GPIO_Low_Speed` | 低速输出 |
| `GPIO_PuPd` | `GPIO_PuPd_UP` | 上拉 |

### 5. 主循环灯效逻辑
```c
while(1)
{
    // 单灯：PF6
    GPIO_ResetBits(GPIOF, GPIO_Pin_6);
    Delay(0xffffff);
    GPIO_SetBits(GPIOF, GPIO_Pin_6);

    // 单灯：PF7
    GPIO_ResetBits(GPIOF, GPIO_Pin_7);
    Delay(0xffffff);
    GPIO_SetBits(GPIOF, GPIO_Pin_7);

    // 单灯：PF8
    GPIO_ResetBits(GPIOF, GPIO_Pin_8);
    Delay(0xffffff);
    GPIO_SetBits(GPIOF, GPIO_Pin_8);

    // 双灯：PF6 + PF7
    GPIO_ResetBits(GPIOF, GPIO_Pin_6);
    GPIO_ResetBits(GPIOF, GPIO_Pin_7);
    Delay(0xffffff);
    GPIO_SetBits(GPIOF, GPIO_Pin_6);
    GPIO_SetBits(GPIOF, GPIO_Pin_7);

    // 双灯：PF7 + PF8
    GPIO_ResetBits(GPIOF, GPIO_Pin_7);
    GPIO_ResetBits(GPIOF, GPIO_Pin_8);
    Delay(0xffffff);
    GPIO_SetBits(GPIOF, GPIO_Pin_7);
    GPIO_SetBits(GPIOF, GPIO_Pin_8);

    // 双灯：PF6 + PF8
    GPIO_ResetBits(GPIOF, GPIO_Pin_6);
    GPIO_ResetBits(GPIOF, GPIO_Pin_8);
    Delay(0xffffff);
    GPIO_SetBits(GPIOF, GPIO_Pin_6);
    GPIO_SetBits(GPIOF, GPIO_Pin_8);

    // 三灯全亮
    GPIO_ResetBits(GPIOF, GPIO_Pin_6);
    GPIO_ResetBits(GPIOF, GPIO_Pin_7);
    GPIO_ResetBits(GPIOF, GPIO_Pin_8);
    Delay(0xffffff);
    GPIO_SetBits(GPIOF, GPIO_Pin_6);
    GPIO_SetBits(GPIOF, GPIO_Pin_7);
    GPIO_SetBits(GPIOF, GPIO_Pin_8);
}
```

- 每段先 `GPIO_ResetBits()` 拉低选中引脚点亮 LED，延时后再 `GPIO_SetBits()` 拉高熄灭。
- 依次演示：单灯 PF6 → 单灯 PF7 → 单灯 PF8 → 双灯 PF6+PF7 → 双灯 PF7+PF8 → 双灯 PF6+PF8 → 三灯全亮。
- 注意：这里采用 `GPIO_SetBits()` / `GPIO_ResetBits()` 通过 `BSRRL` / `BSRRH` 操作电平，不会影响同端口其他引脚的输出状态，因此对多引脚组合控制非常方便。

## 主要函数说明

### `LED_GPIO_Config`
```c
void LED_GPIO_Config(void);
```
BSP 层提供的 LED 引脚初始化函数，负责使能 GPIOF 时钟并把 PF6、PF7、PF8 配置为推挽输出模式（上拉、低速）。

### `GPIO_SetBits`
```c
void GPIO_SetBits(GPIO_TypeDef *GPIOx, uint16_t GPIO_Pin);
```
将指定 GPIO 引脚置为高电平，写 `BSRRL` 寄存器。

### `GPIO_ResetBits`
```c
void GPIO_ResetBits(GPIO_TypeDef *GPIOx, uint16_t GPIO_Pin);
```
将指定 GPIO 引脚置为低电平，写 `BSRRH` 寄存器。

## 注意事项
- `LED_GPIO_Config()` 中使用的 `RCC_AHB1PeriphClockCmd` 与 `GPIO_Low_Speed` 属于标准库风格接口，需保证对应底层头文件与实现已提供（例如 `stm32f4xx_rcc.h`）。
- `Delay()` 使用空循环实现，延时时间受编译器优化等级与系统时钟影响，不保证精确。
- `SystemInit()` 为空实现，系统时钟未额外配置，程序运行在复位后的默认时钟下。
- `GPIO_Init()` 内部会遍历 16 个引脚，`GPIO_Pin` 用按位或合并多位时，每位为 1 的引脚都会被配置，注意不要误配置不需要的引脚。
- 外设寄存器访问建议使用 `volatile` 修饰，防止编译器优化。
- 若后续引脚定义改变（例如换板子），只需修改 `bsp_led.c` 中的 `GPIO_Pin` 宏即可，主程序无需改动。

## 实验现象
- 将程序编译并烧录至开发板后，PF6、PF7、PF8 上的三颗 LED 会按"单灯 → 双灯 → 三灯全亮"的顺序循环点亮，呈现出组合花样灯效。