#include <stdio.h>
#include <stdint.h> /* 引入固定宽度整数头文件，定义uint8_t、uint16_t、uint32_t等类型 */

int main(void) /* 主函数入口,void代表无入参 */
{
    /* 定义不同位宽的整数变量 */
    uint8_t  u8  = 0xFF;          /* 0 ~ 255 */
    uint16_t u16 = 1000;          /* 0 ~ 65535 */
    uint32_t u32 = 0x12345678;    /* 0 ~ 4294967295 */
    int      i   = -1;            /* -2147483648 ~ 2147483647 */
    /* 变量的打印格式，%u表示无符号整数，%lu表示无符号长整数，%d表示有符号整数 */
    printf("u8=%u u16=%u u32=%lu i=%d\n",(unsigned)u8, (unsigned)u16, (unsigned long)u32, i);

    /* 定义不同进制的整数变量 */
    uint8_t bin = 0b10101010;     /* 二进制 0b*/
    uint8_t oct = 0255;           /* 八进制 0*/
    uint8_t hex = 0xAF;           /* 十六进制 0x*/
    /* 进制打印格式,%02X表示两位十六进制数 */
    printf("bin=0x%02X oct=0x%02X hex=0x%02X\n", bin, oct, hex);

    /* 嵌入式中位宽必须确定，所以不用 int 存硬件数据;sizeof用于获取数据类型占用字节大小 */
    printf("sizeof(uint8_t)=%zu sizeof(uint16_t)=%zu sizeof(uint32_t)=%zu\n",
        sizeof(uint8_t), sizeof(uint16_t), sizeof(uint32_t));
    return 0;
}