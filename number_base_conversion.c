#include <stdio.h>
#include <stdlib.h>
#define MAX_SIZE 100 // 定义栈的最大容量

// 定义栈结构
typedef struct
{
    int data[MAX_SIZE];
    int top;
} Stack;

void initStack(Stack *s)
{
    s->top = -1;
}

void push(Stack *s, int value)
{
    if (s->top >= MAX_SIZE - 1)
    {
        printf("栈溢出！\n");
        exit(1);
    }
    s->data[++(s->top)] = value;
}

int pop(Stack *s)
{
    if (s->top == -1)
    {
        printf("栈为空！\n");
        exit(1);
    }
    return s->data[(s->top)--];
}
int isEmpty(Stack *s)
{
    return s->top == -1;
}

void conversion(int N, int d)
{
    Stack s;
    initStack(&s);

    if (N == 0)
    {
        printf("0");
        return;
    }
    while (N > 0)
    {
        push(&s, N % d);
        N = N / d;
    }
    while (!isEmpty(&s))
    {
        int val = pop(&s);
        if (val >= 10)
        {
            printf("%c", 'A' + val - 10);
        }
        else
        {
            printf("%d", val);
        }
    }
}

int main()
{
    int N, d;

    printf("请输入十进制数 N: ");
    scanf("%d", &N);

    printf("请输入目标进制 d (例如 2, 8, 16): ");
    scanf("%d", &d);

    if (d < 2 || d > 16)
    {
        printf("请输入 2-16 之间的数字。\n");
        return 0;
    }

    printf("转换结果: ");
    conversion(N, d);
    printf("\n");

    return 0;
}