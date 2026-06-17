#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// 串数据结构核心定义
typedef struct
{
    char *str; // 字符串内容
    int len;   // 字符串长度
} String;

// 判断单词边界（空格/标点/首尾，避免子串误匹配）
int isWordSplit(char c)
{
    return isspace(c) || strchr(",.!?;:\"'()[]", c) || c == '\0';
}

// 核心匹配：查找完整单词，返回起始索引，未找到返回-1
int wordMatch(String text, String target, int startPos)
{
    int textLen = text.len, targetLen = target.len;
    // 遍历文本查找匹配
    for (int i = startPos; i <= textLen - targetLen; i++)
    {
        int j = 0;
        // 不区分大小写匹配字符
        while (j < targetLen && tolower(text.str[i + j]) == tolower(target.str[j]))
            j++;
        // 匹配成功+前后是单词边界，才是完整单词
        if (j == targetLen && (i == 0 || isWordSplit(text.str[i - 1])) && isWordSplit(text.str[i + targetLen]))
        {
            return i;
        }
    }
    return -1;
}

int main()
{
    String text = {NULL, 0}, targetWord = {NULL, 0};
    char fileName[100], wordBuf[100];
    FILE *fp;

    // 1. 读取小说文本文件
    printf("请输入英文小说文件名：");
    scanf("%s", fileName);
    fp = fopen(fileName, "r");
    if (!fp)
    {
        printf("错误：无法打开文件！\n");
        return 1;
    }
    // 获取文件大小，一次性读取内容到串结构
    fseek(fp, 0, SEEK_END);
    text.len = ftell(fp);
    rewind(fp);
    text.str = (char *)malloc(text.len + 1);
    fread(text.str, 1, text.len, fp);
    text.str[text.len] = '\0';
    fclose(fp);

    // 2. 输入待统计的形容词
    printf("请输入要统计的形容词：");
    scanf("%s", wordBuf);
    targetWord.str = wordBuf;
    targetWord.len = strlen(wordBuf);

    // 3. 统计出现次数和位置
    int count = 0, curPos = 0;
    int *posList = NULL; // 存储所有出现位置
    while ((curPos = wordMatch(text, targetWord, curPos)) != -1)
    {
        posList = (int *)realloc(posList, ++count * sizeof(int));
        posList[count - 1] = curPos;
        curPos++; // 从下一个位置继续查找
    }

    // 4. 输出结果
    printf("\n===== 统计结果 =====\n");
    printf("目标形容词：%s\n", wordBuf);
    printf("出现总次数：%d\n", count);
    if (count > 0)
    {
        printf("出现位置（起始索引从0开始）：");
        for (int i = 0; i < count; i++)
        {
            printf("%d ", posList[i]);
        }
        printf("\n");
    }

    // 释放内存
    free(text.str);
    free(posList);
    return 0;
}