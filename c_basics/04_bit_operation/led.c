#include <stdio.h>
#include <assert.h>
#include <stdint.h>
#include <stdbool.h>
#define BIT(n) (1u<<(n)) /* 生成第n位的掩码，1左移n位：只有第n位为1，其余为0 */
#define LED_NUM 8 /* LED数量 */

typedef struct 
{
    uint8_t mask; /* 掩码 */
    bool depressed; /* 按键是否被按下 */
}  key_event_t; /* 定义按键事件结构体，包含掩码和按键状态 */
/* 以上结构体用于表示按键事件，包含按键的掩码和按下状态 */

static inline void mask_set(uint8_t *reg, uint8_t mask){*reg|=mask;}          /* 将寄存器reg的值与掩码mask按位或运算，置位 */
static inline void mask_clear(uint8_t *reg, uint8_t mask){*reg&=~mask;}       /* 将寄存器reg的值与掩码mask按位与运算，清零 */
static inline void mask_toggle(uint8_t *reg, uint8_t mask){*reg^=mask;}       /* 将寄存器reg的值与掩码mask按位异或运算，翻转 */
static inline uint8_t mask_check(uint8_t reg, uint8_t mask){return reg&mask;} /* 将寄存器reg的值与掩码mask按位与运算，判断 */

static void led_on(uint8_t *led_reg, uint8_t led_num) /* 打开指定编号的LED */
{ assert(led_num<LED_NUM) ; mask_set(led_reg, BIT(led_num)); } /* 断言led_num小于LED_NUM，置位 */
static void led_off(uint8_t *led_reg, uint8_t led_num) /* 关闭指定编号的LED */
{ assert(led_num<LED_NUM) ; mask_clear(led_reg, BIT(led_num)); } /* 断言led_num小于LED_NUM，清零 */
static void led_toggle(uint8_t *led_reg, uint8_t led_num) /* 翻转指定编号的LED */
{ assert(led_num<LED_NUM) ; mask_toggle(led_reg, BIT(led_num)); } /* 断言led_num小于LED_NUM，翻转 */
static uint8_t led_check(uint8_t led_reg, uint8_t led_num) /* 检查指定编号的LED是否打开 */
{ assert(led_num<LED_NUM) ; return mask_check(led_reg, BIT(led_num)); } /* 断言led_num小于LED_NUM，判断 */
/* 以上函数都是对寄存器进行位操作的封装，使用掩码来操作指定的位，保证代码的可读性和可维护性。 */

static void key_scan(const bool *keys, int n, key_event_t *events) /* *keys是按键状态数组，n是按键数量，*events是按键事件数组 */
{
    for (int i=0; i<n; i++) /* 遍历按键状态数组 */
    {
        events[i].mask = BIT(i); /* 设置掩码为第i位 */
        events[i].depressed = keys[i]; /* 设置按键状态为keys[i] */
    }
}
/* 以上函数用于扫描按键状态，将按键状态转换为按键事件，方便后续处理。 */

void print_bin(uint8_t val) /* 打印二进制表示 */
{
    for (int i = 7; i >= 0; i--) /* 从高位到低位打印每一位 */
    { printf("%d", (val >> i) & 1); } /* 右移i位后与1按位与运算，得到第i位的值 */
    printf("\n");
}
/* 以上函数用于打印一个8位无符号整数的二进制表示，方便观察寄存器的状态。 */

int main (void)
{
    uint8_t leds = 0; /* 定义一个8位寄存器变量，初始值为0 */
    led_on(&leds, 3); /* 打开第3个LED */
    printf("打开第3个LED后，寄存器的值为：");
    print_bin(leds); 
    led_off(&leds, 3); /* 关闭第3个LED */
    printf("关闭第3个LED后，寄存器的值为: ");
    print_bin(leds); 
    led_toggle(&leds, 3); /* 翻转第3个LED */
    printf("翻转第3个LED后，寄存器的值为: ");
    print_bin(leds); 
    printf("第3个LED是否打开: %s\n", led_check(leds, 3) ? "是" : "否"); /* 检查第3个LED是否打开，?表示条件运算符，:表示否则 */
/* 以上代码演示了如何使用位操作来控制LED的状态，包括打开、关闭、翻转和检查状态。 */

    key_event_t events[3]; /* 定义一个按键事件数组 */
    bool keys[3] = {true, true, false}; /* 定义一个布尔数组，表示按键状态 */
    key_scan(keys, 3, events); /* 扫描按键状态，生成按键事件 */
    for (int i=0; i<3; i++) /* 遍历按键事件数组 */
    {
        if (events[i].depressed) /* 如果按键被按下 */
        { led_on(&leds, i); } /* 打开对应编号的LED */
        else /* 如果按键没有被按下 */
        { led_off(&leds, i); } /* 关闭对应编号的LED */
    }/* 根据按键状态控制LED的开关，按键被按下则打开对应的LED，否则关闭对应的LED。 */

    printf("按键状态对应的LED寄存器值为: ");
    print_bin(leds); /* 打印寄存器值 */
    return 0;
}