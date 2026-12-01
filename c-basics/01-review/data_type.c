#include <stdio.h>

int main() 
{
    int a = 10;
    char b = 'A';
    float c = 3.14;
    
    /*
    这几个数据类型到底占几个字节？
    sizeof() 函数可以用来获取数据类型的字节数
    z：长度修饰符，表示参数类型与 size_t 对
    u：以无符号十进制输出
    */
    printf("int: %zu 字节\n", sizeof(a));
    printf("char: %zu 字节\n", sizeof(b));
    printf("float: %zu 字节\n", sizeof(c));
    
    // 无符号和有符号的区别
    unsigned int u = -1;
    printf("无符号存 -1 会变成: %u\n", u);
    
    return 0;
}