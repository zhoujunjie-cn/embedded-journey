# include<stdio.h>

int main() 
{
    int arr[5] = {1, 2, 3, 4, 5};
    int len = sizeof(arr) / sizeof(int); // 计算数组长度
    for(int i = 0; i < len; i++) // 遍历数组
    {
        //printf("%d ", arr[i]); // 输出数组元素
        printf("%d ", *(arr+i)); // 使用指针访问数组元素
    }
    return 0;
}