#include <stdio.h>

int main() 
{
    int a = 10;
    char b = 'A';
    float c = 3.14;
    
    // 这几个数据类型到底占几个字节？
    printf("int: %zu 字节\n", sizeof(a));
    printf("char: %zu 字节\n", sizeof(b));
    printf("float: %zu 字节\n", sizeof(c));
    
    // 无符号和有符号的区别
    unsigned int u = -1;
    printf("无符号存 -1 会变成: %u\n", u);
    
    return 0;
}