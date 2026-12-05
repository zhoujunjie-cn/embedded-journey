# 01-gpio-reg-blink (寄存器点灯)

- 目标：不依赖库函数，直接操作 STM32F4 寄存器点亮 PF6 的 LED。
- 核心知识点：
  - 开启 GPIOF 时钟 (`RCC_AHB1ENR`)
  - 配置 PF6 为通用输出模式 (`GPIOF_MODER`)
  - 控制 PF6 输出高低电平 (`GPIOF_ODR`)
- 当前状态：板子未到，已在 Keil 中编译通过，并使用软件仿真验证寄存器。