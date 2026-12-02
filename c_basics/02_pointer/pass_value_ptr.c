#include <stdio.h>

/* 值传递：函数接收参数的副本，修改不影响原变量 */
static void add_by_value(int v) /* static表示函数只在本文件可见，void表示无返回值，int v表示传入一个整型参数v */
{
    printf("inside value: %d\n", v + 1);   /* 只是修改了副本v, 不影响原变量 */
}

/* 指针传递：函数接收参数的地址，修改会影响原变量 */
static void add_by_ptr(int *v) /* int *v表示传入一个整型指针参数v */
{
    if (v != NULL) {                       /* 指针入参先判 NULL */
        (*v)++;                            /* 通过指针修改原变量 */
    }
}

int main(void)
{
    int x = 1;

    add_by_value(x); /* 值传递, 传递的是变量x的副本, 不影响原变量 */
    printf("after value: x=%d\n", x);      /* 还是 1 */

    add_by_ptr(&x); /* 指针传递, 传递的是变量x的地址, 会影响原变量 */
    printf("after ptr  : x=%d\n", x);      /* 变成 2 */

    return 0;
}