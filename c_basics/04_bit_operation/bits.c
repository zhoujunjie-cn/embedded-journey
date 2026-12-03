/* |=置位、&=~清零、^=翻转、&判断 + 寄存器字段写法 */
#include <stdio.h>
#include <stdint.h>
#define BIT(n) (1u << (n)) /* 生成第n位的掩码，1左移n位：只有第n位为1，其余为0 */

int main(void)
{
    uint32_t reg = 0;              /* 定义一个32位寄存器变量，初始值为0 */
    reg |= BIT(3);                 /* 置位 bit3, 或运算|（有1则为1）：目标bit设1，其他不变 */
    printf("set   : 0x%08lX\n", (unsigned long)reg); /* 打印寄存器值，%08lX表示8位十六进制数，左边补零 */
    reg &= ~BIT(3);                /* 清零 bit3，与运算&（全1才为1）：目标bit设0，其他不变 */
    printf("clear : 0x%08lX\n", (unsigned long)reg); 
    reg ^= BIT(3);                 /* 翻转 bit3，异或运算^（0变1，1变0）：目标bit翻转，其他不变 */
    printf("toggle: 0x%08lX\n", (unsigned long)reg);

    if (reg & BIT(3))              /* 判断 bit3 是否为1，与运算&（全1才为1）：目标bit为1则为真，其他不变 */
    {            
        printf("bit3 = 1\n");
    } 
    else 
    {
        printf("bit3 = 0\n");
    }

    /* 寄存器字段：先把 bit1~3 清零，再写入 101 */
    uint8_t cfg = 0xF0;           /* 假设寄存器初始值为 0xF0=1111 0000 */
    /* 0x07<<1=1110,0000&~1110 = bit1~3 清零，0x05<<1=1010 放到bit1~3 */
    cfg = (cfg & ~(0x07u << 1)) | (0x05u << 1);printf("cfg=0x%02X\n", cfg); /* %02X表示2位十六进制数，左边补零 */

    /* 取低4位和高4位 */
    uint8_t val = 0xAB;           /* 假设寄存器值为 0xAB=1010 1011 */
    /* 0x0F=0000 1111，1010 1011&0000 1111 与（全1才为1）取低4位1011；1010 1011>>4=右移4位=0000 1010&0000 1111取高4位1010 */
    printf("low4=0x%X high4=0x%X\n",val& 0x0F, (val >> 4) & 0x0F);         /* 取低4位和高4位，%X表示十六进制数 */
    uint8_t new_val = val>>4<<4 | (val&0x0F); /* 先取高4位右移4位，再左移4位，低4位清零；再与低4位或运算，得到新值 */
    printf("new_val=0x%02X\n", new_val); /* 打印新值，%02X表示2位十六进制数，左边补零 */
    return 0;
}