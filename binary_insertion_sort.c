#include <stdio.h>
#include <string.h>

// 定义学生结构体：姓名 + 成绩
typedef struct
{
    char name[20];
    int score;
} Student;

// 折半插入排序（按成绩 降序 排序）
void binaryInsertSort(Student stu[], int n)
{
    int i, j, low, high, mid;
    Student temp;

    for (i = 1; i < n; i++)
    {
        temp = stu[i]; // 取出待插入元素
        low = 0;
        high = i - 1;

        // 折半查找插入位置（降序规则）
        while (low <= high)
        {
            mid = (low + high) / 2;
            // 降序：当前中间元素 < 待插入值，去左半区找
            if (stu[mid].score < temp.score)
            {
                high = mid - 1;
            }
            else
            {
                low = mid + 1;
            }
        }

        // 元素后移，腾出插入位置
        for (j = i - 1; j >= high + 1; j--)
        {
            stu[j + 1] = stu[j];
        }
        stu[high + 1] = temp; // 插入元素
    }
}

int main()
{
    // 初始化10个女生姓名和成绩
    Student girls[10] = {
        {"a", 85},
        {"b", 92},
        {"c", 78},
        {"d", 96},
        {"e", 88},
        {"f", 72},
        {"g", 90},
        {"h", 81},
        {"i", 75},
        {"j", 83}};
    int n = 10;

    printf("===== 排序前 成绩列表 =====\n");
    for (int i = 0; i < n; i++)
    {
        printf("%s\t%d\n", girls[i].name, girls[i].score);
    }

    // 调用折半插入排序
    binaryInsertSort(girls, n);

    printf("\n===== 折半插入排序后（成绩降序）=====\n");
    for (int i = 0; i < n; i++)
    {
        printf("%s\t%d\n", girls[i].name, girls[i].score);
    }

    return 0;
}