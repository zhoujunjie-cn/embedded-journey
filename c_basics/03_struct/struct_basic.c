/* 结构体定义、指定初始化、指针访问成员 */
#include <stdio.h>
#include <stdint.h>

typedef struct        /* typedef 给结构体起别名 sensor_t ，之后直接用sensor_t 定义变量 */
{
    uint8_t  id;     
    uint16_t adc;     
} sensor_t;           /* 结构体类型 sensor_t 定义了两个成员变量 id 和 adc */

int main(void) 
{
    /* 指定初始化，写.成员名=值，顺序无关 */
    sensor_t s = { .id = 1, .adc = 1023 }; /* 定义结构体变量 s 并初始化成员 id 为 1，adc 为 1023 */
    printf("id=%u adc=%u\n", (unsigned)s.id, (unsigned)s.adc); /* 打印结构体成员的值，%u表示无符号整数 */

    /* 指针访问成员用 ->运算符 */
    sensor_t *ps = &s; /* 定义结构体指针 ps 指向结构体变量 s */
    printf("id=%u adc=%u\n", (unsigned)ps->id, (unsigned)ps->adc); 

    /* 结构体赋值是浅拷贝 */
    sensor_t t = s;     /* 定义结构体变量 t 并将 s 的值赋给 t，t 和 s 是两个独立的结构体变量 */
    t.id = 2;           /* 修改 t 的成员 id 为 2，不影响 s 的成员 id */
    printf("s.id=%u t.id=%u\n", (unsigned)s.id, (unsigned)t.id); /* 打印 s 和 t 的成员 id 的值，s.id 仍为 1，t.id 为 2 */

    return 0;
}