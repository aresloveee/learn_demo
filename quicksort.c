#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// 快速排序
void quickSort(int arr[], int left, int right)
{
    if (left >= right)
        return;

    int pivot = arr[left]; // 基准值
    int i = left, j = right;

    while (i < j)
    {
        // 从右往左找小于基准的数
        while (i < j && arr[j] >= pivot)
            j--;
        arr[i] = arr[j];

        // 从左往右找大于基准的数
        while (i < j && arr[i] <= pivot)
            i++;
        arr[j] = arr[i];
    }
    arr[i] = pivot; // 基准归位

    // 递归左右区间
    quickSort(arr, left, i - 1);
    quickSort(arr, i + 1, right);
}

int main()
{
    int arr[20];
    int i;

    // 设置随机数种子
    srand((unsigned)time(NULL));

    // 生成20个 0~999 随机整数
    printf("原始数组：\n");
    for (i = 0; i < 20; i++)
    {
        arr[i] = rand() % 1000;
        printf("%d ", arr[i]);
    }
    printf("\n\n");

    // 快速排序
    quickSort(arr, 0, 19);

    // 输出排序后结果
    printf("快速排序后：\n");
    for (i = 0; i < 20; i++)
    {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}