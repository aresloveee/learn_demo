#include <stdio.h>
#include <string.h>

#define N 3 // 停车场最多停3辆车（可改）

// 车辆信息
typedef struct
{
    char id[10];
    int time;
} Car;

// 栈：停车场
Car park[N];
int top = -1;

// 队列：便道
Car wait[10];
int front = 0, rear = 0;

// 临时栈（让路用）
Car temp[N];
int t = -1;

// 车辆到达
void arrive(char *id, int time)
{
    if (top < N - 1)
    {
        strcpy(park[++top].id, id);
        park[top].time = time;
        printf("车辆 %s 进入停车场\n", id);
    }
    else
    {
        strcpy(wait[rear++].id, id);
        printf("停车场满，车辆 %s 进入便道等候\n", id);
    }
}

// 车辆离开
void leave(char *id, int time)
{
    // 找到要离开的车，后面的车先移到临时栈
    while (strcmp(park[top].id, id) != 0)
    {
        temp[++t] = park[top--];
    }

    // 该车离开，计费
    Car c = park[top--];
    printf("车辆 %s 离开，停留 %d 单位，缴费 %d 元\n",
           c.id, time - c.time, (time - c.time) * 1);

    // 临时栈的车开回来
    while (t >= 0)
    {
        park[++top] = temp[t--];
    }

    // 便道第一辆车进停车场
    if (front < rear && top < N - 1)
    {
        strcpy(park[++top].id, wait[front++].id);
        printf("便道车辆 %s 进入停车场\n", park[top].id);
    }
}

int main()
{
    int op, t;
    char id[10];
    while (1)
    {
        printf("\n1 到达  2 离开  0 退出\n请选择：");
        scanf("%d", &op);

        if (op == 1)
        {
            printf("车牌号 到达时间：");
            scanf("%s %d", id, &t);
            arrive(id, t);
        }
        else if (op == 2)
        {
            printf("车牌号 离开时间：");
            scanf("%s %d", id, &t);
            leave(id, t);
        }
        else
        {
            break;
        }
    }
    return 0;
}