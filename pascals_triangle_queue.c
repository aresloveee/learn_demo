#include <stdio.h>
#include <stdlib.h>

#define MAXSIZE 50

// 队列的定义
typedef struct {
    int data[MAXSIZE];
    int front;
    int rear;
} Queue;

// 初始化队列
void initQueue(Queue *q) {
    q->front = 0;
    q->rear = 0;
}

// 判断队列是否为空
int isEmpty(Queue *q) {
    return q->front == q->rear;
}

// 入队
void enQueue(Queue *q, int value) {
    if ((q->rear + 1) % MAXSIZE == q->front) {
        printf("队列已满\n");
        return;
    }
    q->data[q->rear] = value;
    q->rear = (q->rear + 1) % MAXSIZE;
}

// 出队
int deQueue(Queue *q) {
    if (isEmpty(q)) {
        printf("队列为空\n");
        return -1;
    }
    int value = q->data[q->front];
    q->front = (q->front + 1) % MAXSIZE;
    return value;
}

// 打印杨辉三角
void printYangHuiTriangle(int n) {
    Queue q;
    initQueue(&q);
    enQueue(&q, 1);
    printf("%d\n", 1);
    if (n == 1) return;

    enQueue(&q, 1);
    printf("%d %d\n", 1, 1);
    for (int i = 2; i < n; i++) {
        enQueue(&q, 1); 
        int prev = 1; 
        int current;
        
        for (int j = 1; j < i; j++) {
            current = deQueue(&q);
            enQueue(&q, prev + current); 
            prev = current;
        }
        
        enQueue(&q, 1); 
        Queue temp_q;
        initQueue(&temp_q);
        while (!isEmpty(&q)) {
            int val = deQueue(&q);
            printf("%d ", val);
            enQueue(&temp_q, val);
        }
        printf("\n");
        q = temp_q;
    }
}

int main() {
    int n = 10;
    printf("杨辉三角（前%d行）:\n", n);
    printYangHuiTriangle(n);
    return 0;
}