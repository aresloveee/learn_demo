# 二叉搜索树递减打印

## 概述

构建一棵二叉搜索树（BST），并按递减次序（从大到小）输出所有节点值的 C 语言程序。

## 数据结构

### TreeNode 结构体
```c
typedef struct TreeNode {
    int val;                  // 节点值
    struct TreeNode *left;    // 左子节点指针
    struct TreeNode *right;   // 右子节点指针
} TreeNode;
```

## 核心函数

| 函数名 | 功能描述 |
|-------|---------|
| `insert` | 向 BST 中插入一个节点（递归） |
| `printDescending` | 递减次序打印（右→根→左 的中序变体遍历） |
| `freeTree` | 递归释放二叉树所有节点的内存 |

### 插入规则
- 新值 < 当前节点值：递归插入左子树
- 新值 ≥ 当前节点值：递归插入右子树
- 遇到空位置则创建新节点

### 递减打印原理

二叉搜索树的**中序遍历**（左→根→右）输出的是**升序**序列。将遍历顺序改为**右→根→左**即可得到**降序**输出：

```c
void printDescending(TreeNode* root) {
    if (root == NULL) return;
    printDescending(root->right);   // 先访问右子树（较大值）
    printf("%d\n", root->val);      // 输出当前节点
    printDescending(root->left);    // 再访问左子树（较小值）
}
```

## 程序流程

1. 输入元素个数 n
2. 依次输入 n 个互不相同的整数，逐个插入 BST
3. 按递减次序打印所有节点值
4. 释放二叉树内存

## 适用场景

二叉搜索树遍历的变体练习，理解中序遍历与排序顺序的关系。
