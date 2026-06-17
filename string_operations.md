# 串基本操作

## 概述

实现字符串（定长顺序存储）基本操作的 C 语言程序，包括赋值、连接、比较、替换、插入、删除、取子串和模式匹配。

## 数据结构

### String 结构体（定长顺序串）
```c
typedef struct {
    char ch[MAXSIZE];   // 字符数组，MAXSIZE=100
    int length;         // 当前串长度
} String;
```

## 核心函数

| 函数名 | 功能描述 | 时间复杂度 |
|-------|---------|-----------|
| `StrLength` | 返回串长度 | O(1) |
| `StrEmpty` | 判断是否为空串 | O(1) |
| `StrAssign` | 将 C 字符串赋值给 String | O(n) |
| `StrConcat` | 连接两个串 | O(n+m) |
| `StrCompare` | 逐字符比较两个串的大小 | O(min(n,m)) |
| `StrReplace` | 在指定位置替换子串 | O(n) |
| `StrInsert` | 在指定位置插入子串 | O(n) |
| `SubString` | 取指定位置和长度的子串 | O(len) |
| `StrDelete` | 删除指定位置和长度的子串 | O(n) |
| `StrIndex` | 朴素模式匹配，返回子串首次出现位置 | O(n×m) |

### 模式匹配算法（StrIndex）

使用**朴素匹配算法**（Brute-Force）：
1. 从主串位置 pos 开始
2. 逐字符与模式串比较
3. 匹配失败时回溯：`i = i - j + 1, j = 0`
4. 匹配成功返回位置，失败返回 0

## 测试函数

`testStringOperations()` 按顺序测试所有操作：
1. 赋值 s1="Hello", s2=" World"
2. 连接 s3 = s1 + s2 = "Hello World"
3. 比较 s1 和 s2
4. 在位置 7 插入 "Beautiful " → "Hello Beautiful World"
5. 取子串 (7,9) → "Beautiful"
6. 删除子串 (7,9)
7. 查找 "World" 位置
8. 替换子串 (7,5) 为 "Everyone"

## 适用场景

数据结构中串的定长顺序存储实现，涵盖串的基本运算。
