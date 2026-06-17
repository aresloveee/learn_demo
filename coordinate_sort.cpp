//
// Created by Zhang on 2026/3/13.
//项目一：排序问题

//1、问题描述

//已知平面上n个点的坐标（xi,yi）,要求将这些点按x轴坐标值的升序排列，对于x坐标值相同的点，则按y值的升序排列。
#include<stdio.h>
int main ()
{
    int n;
    printf ("请输入坐标个数");
    scanf ("%d",&n);
    int x[n];
    int y[n];
    for (int i=0;i<n;i++)
    {
        printf ("请输入坐标,格式为：x,y ");
        scanf ("%d,%d",&x[i],&y[i]);

    }
    for (int i=0;i<n-1;i++)
    {
        for (int j=0;j<n-i-1;j++)
        {
            if (x[j]>x[j+1]||(x[j]==x[j+1]&&y[j]>y[j+1]))
            {
                int temp=x[j];
                x[j]=x[j+1];
                x[j+1]=temp;
                int temp2=y[j];
                y[j]=y[j+1];
                y[j+1]=temp2;
            }
        }
    }
    printf ("排序后的坐标为：");
    for (int i=0;i<n;i++)
    {
        printf ("(%d,%d) ",x[i],y[i]);
    }
   return 0;
}