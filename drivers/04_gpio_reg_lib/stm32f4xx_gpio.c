#include "stm32f4xx_gpio.h" /* 包含头文件，头文件中包含了寄存器映射相关代码和GPIO的函数声明 */

void GPIO_SetBits(GPIO_TypeDef * GPIOx,uint16_t GPIO_Pin) // 置高电平函数 `GPIO_SetBits`
{
	GPIOx->BSRRL = GPIO_Pin;
}
// BSRRL：端口位设置寄存器的低 16 位（BSRR Low），是 STM32 专门用来置位引脚的只写寄存器。
// 原理：向 BSRRL 的第 n 位写 1，就会自动把对应引脚的输出电平置为高；写 0 不会产生任何影响。

void GPIO_ResetBits(GPIO_TypeDef * GPIOx,uint16_t GPIO_Pin) // 置低电平函数 `GPIO_ResetBits`
{
	GPIOx->BSRRH = GPIO_Pin;
}
// BSRRH：端口位设置寄存器的高 16 位（BSRR High），专门用来复位引脚的只写寄存器。
// 原理：向 `BSRRH` 的第 n 位写 1，就会自动把对应引脚的输出电平拉低；写 0 无影响。