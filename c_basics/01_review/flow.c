#include <stdio.h>

static const char *state_name(int s) /* static表示函数只在本文件可见，const表示返回值不可修改 */
{
    switch (s) 
    {
    case 0:  return "IDLE";        /* 空闲状态 */
    case 1:  return "RUN";         /* 运行状态 */
    case 2:  return "STOP";        /* 停止状态 */
    default: return "UNKNOWN";     /* 未知状态 */
    }
}
int main(void)
{
    for (int i = 0; i < 3; i++)    
    {
        if (i == 1) continue;      /* 遇到1，跳过本次，继续下一轮 */
        printf("for i=%d\n", i);   
    }

    /* while循环,先判断条件 */
    int n = 0;
    while (n < 2) 
    {
        n++;
    }
    printf("n=%d\n", n);

    /* switch */
    printf("state=%s\n", state_name(2)); /* 传入2，匹配case2，返回"STOP" */
    printf("state=%s\n", state_name(9)); /* 传入9，匹配default，返回"UNKNOWN" */
    return 0;
}