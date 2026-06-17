//
// Created by Zhang on 2026/3/13.
//
#include <time.h>
#include <stdlib.h>
#include<stdio.h>
//定义坐标结构体
typedef struct
{
    int x;
    int y;
}coordinate;
//寻找价值最高建筑
coordinate findmax(int n,int m,int *a)
{
    coordinate co;
    int max=-1;
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
        {
            if (*(a+i*m+j)>max)
            {
                max=*(a+i*m+j);
                co.x=i;
                co.y=j;
            }
        }
    }
    return co;
}
//创建一个地图
int * createMap(int n,int m)
{

    int *a = (int*)malloc(n * m * sizeof(int));
    if (a == NULL)
    {
        printf("内存分配失败\n");
        return NULL;
    }
    srand(time(NULL));
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
        {
            *(a+i*m+j) = rand()% 100;
        }
    }
    return a;
}
//打印原地图
void printmap(int n,int m,int *a)
{
    printf("\n原始地图:\n");
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
        {
            printf("%3d ", *(a + i * m + j));
        }
        printf("\n");
    }
}
//打印轰炸后地图
void printnewmap(int n,int m,int *a)
{
    printf("\n轰炸后地图:\n");
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
        {
            printf("%3d ",*(a+i*m+j));
        }
        printf("\n");
    }
    printf("\n");
}
//轰炸逻辑
int *removeMap(int *n,int *m,int *a,int k,int *p)
{
    if (k < 1 || k > *n || k > *m)
    {
        printf("\n");
        printf("轰炸次数错误");
        printf("\n");
        return 0;
    }
    int *current_a = a;
    for (int i = 0; i < k; i++)
    {
        int new_n= *n -1;
        int new_m= *m -1;
        int *new_p=(int*)malloc(new_n*new_m*sizeof(int));
        if (new_p == NULL) {
            printf("内存分配失败\n");
            return 0;
        }
        coordinate co=findmax(*n, *m, current_a);
        int new_i = 0, new_j = 0;

            for (int t = 0; t < *n; t++)
            {
                if (t==co.x)
                {
                    continue;
                }
                new_j = 0;
                for (int j = 0; j < *m; j++)
                {
                    if (j==co.y)
                    {
                        continue;
                    }
                    *(new_p + new_i * new_m + new_j) = *(current_a + t * (*m) + j);
                    new_j++;
                }
                new_i++;
            }
        if (i > 0) {
            free(current_a);
        }
        current_a = new_p;
            *m=new_m;
            *n=new_n;
    }
    p = current_a;
    return p;
}
int main()
{
    int *p;
    int n,m;
    int *p1=&n;
    int *p2=&m;
    printf("\n");
    printf("请输入行数和列数格式为: n,m ");
    printf("\n");
    scanf("%d,%d",&n,&m);
    int *a=createMap(n,m);
    printmap(n,m,a);
    int k;
    printf("请输入轰炸次数");
    scanf("%d",&k);
    int *b=removeMap(p1,p2,a,k,p);
    printnewmap(n,m,b);
    free(a);
    if (b != NULL) {
        free(b);
    }
    return 0;
}
