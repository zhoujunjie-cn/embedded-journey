# include<stdio.h>
int main() 
{
    // 计算10个数的平均值，并输出小于平均值的数
    float a[10]={1.0,2.0,3.0,4.0,5.0,6.0,7.0,8.0,9.0,10.0};
    float sum=0.0; //计算总和

    // for循环计算平均值
    for(int i=0;i<10;i++) // 遍历数组
    {
        sum+=a[i]; //累加
    }
    float n=sum/10; //计算平均值
    printf("平均值为%4.1f\n",n);

    // 输出小于平均值的数
    printf("小于平均值的数为:\n");
    for(int i=0;i<10;i++) // 遍历数组
    {
        if (a[i] < n) // 判断是否小于平均值
        {
            printf("%4.1f\n",a[i]); // 输出小于平均值的数
        }
    }
    return 0;
}