#include <stdio.h>
#include <stdlib.h>

// 二叉树节点结构
typedef struct TreeNode {
    int val;
    struct TreeNode *left;
    struct TreeNode *right;
} TreeNode;

// 向二叉搜索树插入节点
TreeNode* insert(TreeNode* root, int val) {
    if (root == NULL) {
        TreeNode* node = (TreeNode*)malloc(sizeof(TreeNode));
        node->val = val;
        node->left = NULL;
        node->right = NULL;
        return node;
    }
    if (val < root->val) {
        root->left = insert(root->left, val);
    } else {
        root->right = insert(root->right, val);
    }
    return root;
}

// 递归按递减次序打印（右 -> 根 -> 左）
void printDescending(TreeNode* root) {
    if (root == NULL) return;
    printDescending(root->right);   // 先访问右子树（更大值）
    printf("%d\n", root->val);      // 输出当前节点值
    printDescending(root->left);    // 再访问左子树（较小值）
}

// 释放二叉树内存
void freeTree(TreeNode* root) {
    if (root == NULL) return;
    freeTree(root->left);
    freeTree(root->right);
    free(root);
}

int main() {
    int n;
    printf("请输入元素个数: ");
    scanf("%d", &n);

    TreeNode* root = NULL;
    printf("请输入%d个各不相同的整数: ", n);
    for (int i = 0; i < n; ++i) {
        int val;
        scanf("%d", &val);
        root = insert(root, val);
    }

    printf("递减次序输出:\n");
    printDescending(root);

    freeTree(root);
    return 0;
}