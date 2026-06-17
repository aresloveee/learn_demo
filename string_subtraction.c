#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAXSIZE 100

typedef struct
{
    char ch[MAXSIZE];
    int length;
} String;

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

// 串相减：求S中不包含在T中的字符构成的新串R
void StringSubtraction(String s, String t, String *r, int positions[])
{
    int found[256] = {0}; // 标记T中出现的字符
    int resultPos = 0;

    // 标记T中出现的所有字符
    for (int i = 0; i < t.length; i++)
    {
        found[(unsigned char)t.ch[i]] = 1;
    }

    // 遍历S，找出不在T中的字符
    for (int i = 0; i < s.length; i++)
    {
        if (!found[(unsigned char)s.ch[i]])
        {
            // 检查是否已经在R中
            int exists = 0;
            for (int j = 0; j < resultPos; j++)
            {
                if (r->ch[j] == s.ch[i])
                {
                    exists = 1;
                    break;
                }
            }

            if (!exists)
            {
                r->ch[resultPos] = s.ch[i];
                positions[resultPos] = i + 1; // 位置从1开始
                resultPos++;
            }
        }
    }

    r->ch[resultPos] = '\0';
    r->length = resultPos;
}

void testStringSubtraction()
{
    String s, t, r;
    int positions[MAXSIZE] = {0};
    char strS[] = "programming";
    char strT[] = "gram";

    StrAssign(&s, strS);
    StrAssign(&t, strT);

    printf("=== 串相减测试 ===\n");
    printf("S: %s\n", s.ch);
    printf("T: %s\n", t.ch);

    StringSubtraction(s, t, &r, positions);

    printf("R: %s\n", r.ch);
    printf("字符位置信息:\n");
    for (int i = 0; i < r.length; i++)
    {
        printf("字符 '%c' 在S中第一次出现的位置: %d\n", r.ch[i], positions[i]);
    }
}

int main()
{
    testStringSubtraction();
    return 0;
}