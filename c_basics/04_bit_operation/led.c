#include <stdio.h>
#include <assert.h>
#include <stdint.h>
 
#define BIT(n) (1u<<(n)) /* 生成第n位的掩码，1左移n位：只有第n位为1，其余为0 */
#define LED_NUM 8 /* LED数量 */

static inline void mask_set(uint8_t *reg, uint8_t mask){*reg|=mask;} /* 将寄存器reg的值与掩码mask按位或运算，置位 */
static inline void mask_clear(uint8_t *reg, uint8_t mask){*reg&=~mask;} /* 将寄存器reg的值与掩码mask按位与运算，清零 */

static void led_on(uint8_t *led_reg, uint8_t led_num) /* 打开指定编号的LED */
{
    assert(led_num<LED_NUM); /* 断言led_num小于LED_NUM */
    mask_set(led_reg, BIT(led_num)); /* 置位 */
}
static void led_off(uint8_t *led_reg, uint8_t led_num) /* 关闭指定编号的LED */
{
    assert(led_num<LED_NUM); /* 断言led_num小于LED_NUM */
    mask_clear(led_reg, BIT(led_num)); /* 清零 */
}

int main (void)
{
    uint8_t leds = 0; /* 定义一个8位寄存器变量，初始值为0 */
    led_on(&leds, 3); /* 打开第3个LED */
    printf("打开第3个LED后，寄存器的值为: 0x%02X\n", leds); /* 打印寄存器值，%02X表示2位十六进制数，左边补零 */
    led_off(&leds, 3); /* 关闭第3个LED */
    printf("关闭第3个LED后，寄存器的值为: 0x%02X\n", leds); /* 打印寄存器值，%02X表示2位十六进制数，左边补零 */
    return 0;
}