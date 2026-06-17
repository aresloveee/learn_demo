#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAXSIZE 100

typedef struct
{
    char ch[MAXSIZE];
    int length;
} String;

// 判串长
int StrLength(String s)
{
    return s.length;
}

// 判空串
int StrEmpty(String s)
{
    return s.length == 0;
}

// 串赋值
void StrAssign(String *s, char *t)
{
    int i = 0;
    while (t[i] != '\0' && i < MAXSIZE - 1)
    {
        s->ch[i] = t[i];
        i++;
    }
    s->ch[i] = '\0';
    s->length = i;
}

//  串连接
void StrConcat(String *s, String t1, String t2)
{
    if (t1.length + t2.length >= MAXSIZE)
    {
        printf("Error: String overflow!\n");
        return;
    }

    int i;
    for (i = 0; i < t1.length; i++)
    {
        s->ch[i] = t1.ch[i];
    }
    for (i = 0; i < t2.length; i++)
    {
        s->ch[t1.length + i] = t2.ch[i];
    }
    s->ch[t1.length + t2.length] = '\0';
    s->length = t1.length + t2.length;
}

// 串比较
int StrCompare(String s1, String s2)
{
    int i = 0;
    while (i < s1.length && i < s2.length)
    {
        if (s1.ch[i] != s2.ch[i])
        {
            return s1.ch[i] - s2.ch[i];
        }
        i++;
    }
    return s1.length - s2.length;
}

// 串替换
void StrReplace(String *s, int pos, int len, String t)
{
    if (pos < 1 || pos > s->length || len < 0 || pos + len - 1 > s->length)
    {
        printf("Error: Invalid position or length!\n");
        return;
    }

    if (s->length - len + t.length >= MAXSIZE)
    {
        printf("Error: String overflow after replacement!\n");
        return;
    }

    // 删除指定位置的子串
    for (int i = pos + len - 1; i < s->length; i++)
    {
        s->ch[i - len] = s->ch[i];
    }
    s->length -= len;

    // 插入新串
    for (int i = s->length - 1; i >= pos - 1; i--)
    {
        s->ch[i + t.length] = s->ch[i];
    }
    for (int i = 0; i < t.length; i++)
    {
        s->ch[pos - 1 + i] = t.ch[i];
    }
    s->length += t.length;
    s->ch[s->length] = '\0';
}

//串插入
void StrInsert(String *s, int pos, String t)
{
    if (pos < 1 || pos > s->length + 1)
    {
        printf("Error: Invalid position for insertion!\n");
        return;
    }

    if (s->length + t.length >= MAXSIZE)
    {
        printf("Error: String overflow after insertion!\n");
        return;
    }

    for (int i = s->length - 1; i >= pos - 1; i--)
    {
        s->ch[i + t.length] = s->ch[i];
    }
    for (int i = 0; i < t.length; i++)
    {
        s->ch[pos - 1 + i] = t.ch[i];
    }
    s->length += t.length;
    s->ch[s->length] = '\0';
}

//取子串
void SubString(String *sub, String s, int pos, int len)
{
    if (pos < 1 || pos > s.length || len < 0 || pos + len - 1 > s.length)
    {
        printf("Error: Invalid parameters for substring!\n");
        sub->length = 0;
        sub->ch[0] = '\0';
        return;
    }

    int i;
    for (i = 0; i < len; i++)
    {
        sub->ch[i] = s.ch[pos + i - 1];
    }
    sub->ch[i] = '\0';
    sub->length = len;
}

//串删除
void StrDelete(String *s, int pos, int len)
{
    if (pos < 1 || pos > s->length || len < 0 || pos + len - 1 > s->length)
    {
        printf("Error: Invalid parameters for deletion!\n");
        return;
    }

    for (int i = pos + len - 1; i < s->length; i++)
    {
        s->ch[i - len] = s->ch[i];
    }
    s->length -= len;
    s->ch[s->length] = '\0';
}

//  求子串位置
int StrIndex(String s, String t, int pos)
{
    if (pos < 1 || pos > s.length || t.length == 0 || t.length > s.length - pos + 1)
    {
        return 0;
    }

    int i = pos - 1, j = 0;
    while (i < s.length && j < t.length)
    {
        if (s.ch[i] == t.ch[j])
        {
            i++;
            j++;
        }
        else
        {
            i = i - j + 1;
            j = 0;
        }
    }

    if (j >= t.length)
    {
        return i - j + 1;
    }
    else
    {
        return 0;
    }
}

void testStringOperations()
{
    String s1, s2, s3, sub, result;
    char str1[] = "Hello";
    char str2[] = " World";

    StrAssign(&s1, str1);
    StrAssign(&s2, str2);

    printf("=== 串基本操作测试 ===\n");
    printf("s1: %s, 长度: %d\n", s1.ch, StrLength(s1));
    printf("s2: %s, 长度: %d\n", s2.ch, StrLength(s2));

    StrConcat(&s3, s1, s2);
    printf("s1 + s2 = %s, 长度: %d\n", s3.ch, StrLength(s3));

    printf("s1 与 s2 比较结果: %d\n", StrCompare(s1, s2));

    String insertStr;
    StrAssign(&insertStr, "Beautiful ");
    StrInsert(&s3, 7, insertStr);
    printf("插入后: %s\n", s3.ch);

    SubString(&sub, s3, 7, 9);
    printf("子串(7,9): %s\n", sub.ch);

    StrDelete(&s3, 7, 9);
    printf("删除后: %s\n", s3.ch);

    String pattern;
    StrAssign(&pattern, "World");
    printf("'World' 在 s3 中的位置: %d\n", StrIndex(s3, pattern, 1));

    String replaceStr;
    StrAssign(&replaceStr, "Everyone");
    StrReplace(&s3, 7, 5, replaceStr);
    printf("替换后: %s\n", s3.ch);
}

int main()
{
    testStringOperations();
    return 0;
}