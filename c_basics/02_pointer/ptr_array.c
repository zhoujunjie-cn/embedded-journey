#include <stdio.h>
#include <stdint.h> /* 引入 stdint.h 头文件以使用 uint8_t 类型 */

int main(void)
{
    /* 定义一个 uint8_t 类型的数组 buf，包含 4 个元素，分别为 10、20、30、40 */
    uint8_t buf[4] = {10, 20, 30, 40};

    /* size_t 是无符号整型，sizeof(buf) 是总字节数；sizeof(buf[0]) 是单个元素大小 */
    for (size_t i = 0; i < sizeof(buf) / sizeof(buf[0]); i++) /* 计算数组元素个数，遍历数组并打印每个元素的值 */
    {
        printf("%u ", (unsigned)buf[i]); /* 打印数组元素，%u表示无符号整数，使用 unsigned 类型转换以确保正确显示 */
    }
    printf("\n");

    uint8_t *p = buf;              /* 数组名就是首元素地址,把地址赋给指针p */
    /* p 是指向 buf 数组首元素的指针，类型为 uint8_t* */
    printf("p[0]=%u *(p+1)=%u\n", (unsigned)p[0], (unsigned)*(p + 1)); /* 打印 p[0] 和 *(p + 1) 的值，验证数组下标和指针偏移的等价性 */

    /* p[i] 等价于 *(p + i),数组下标本质就是指针偏移 */
    printf("p[2]=%u\n", (unsigned)p[2]); /* 打印 p[2] 的值，即数组的第三个元素 */

    return 0;
}