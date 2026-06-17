#include <stdio.h>
#include <string.h>

#define MAX 100

// 邻接矩阵存储图
int graph[MAX][MAX];
// 入度数组
int in_degree[MAX];
// 顶点数
int n;

// 拓扑排序
void topologicalSort()
{
    int queue[MAX], front = 0, rear = 0;
    int result[MAX], index = 0;

    // 入度为0的顶点入队
    for (int i = 1; i <= n; i++)
    {
        if (in_degree[i] == 0)
        {
            queue[rear++] = i;
        }
    }

    while (front < rear)
    {
        int u = queue[front++];
        result[index++] = u;

        // 遍历邻接点
        for (int v = 1; v <= n; v++)
        {
            if (graph[u][v] == 1)
            {
                in_degree[v]--;
                if (in_degree[v] == 0)
                {
                    queue[rear++] = v;
                }
            }
        }
    }

    // 输出拓扑序列
    printf("拓扑排序序列：");
    for (int i = 0; i < index; i++)
    {
        printf("%d ", result[i]);
    }
    printf("\n");
}

int main()
{
    // 顶点：1,2,3,4,5,6
    n = 6;
    memset(graph, 0, sizeof(graph));
    memset(in_degree, 0, sizeof(in_degree));

    // 构建有向图边（根据实验给定顶点1-6）
    // 可根据实际图边调整
    graph[1][2] = 1;
    in_degree[2]++;
    graph[1][3] = 1;
    in_degree[3]++;
    graph[2][4] = 1;
    in_degree[4]++;
    graph[3][4] = 1;
    in_degree[4]++;
    graph[4][5] = 1;
    in_degree[5]++;
    graph[4][6] = 1;
    in_degree[6]++;

    topologicalSort();
    return 0;
}