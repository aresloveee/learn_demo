//
// Creat 2026.4.10
// 试写一个算法，判断依次读入的一个以@为结束符的字母序列，是否为形如‘序列1&序列2’模式的字符序列。其中序列1和序列2中都不含字符‘&’，且序列2是序列1的逆序列。
#include<stdio.h>
#include<stdlib.h>
//定义结构体
typedef struct Node
{
    char data;
    struct Node*next;
}Node,*LinkStack;
//初始化栈
LinkStack Creat()
{
    Node *head = (Node *)malloc(sizeof(Node));
    head->next = NULL;
    return head;
}
//判空
int empty(LinkStack top){
    return top->next == NULL;
}

//入栈
int Push(LinkStack top,char e){
    Node* newNode=(Node*)malloc(sizeof(Node));
    if(newNode==NULL){
        printf("新节点内存分配失败！\n");
        return 0;
    }
    newNode->data=e;
    newNode->next = top->next;
    top->next = newNode;
    return 1;
}
//出栈
int Pop(LinkStack top,char* e){
    if(empty(top)){
        printf("栈空！");
        return 0;
    }
    *e=top->next->data;
    Node* temp=top->next;
    top->next=temp->next;
    free(temp);
    return 1;
}
//取栈顶元素
int Top(LinkStack top,char* e){
    if (empty(top))
    {
        printf("栈空！");
        return 0;
    }
    *e=top->next->data;
    return 1;
}
//销毁栈
void Delete(LinkStack* top){
    Node *temp;
    while (*top != NULL)
    {
        temp = *top;
        *top = (*top)->next;
        free(temp);
    }
}
//回文判断
int Judge()
{
    char ch;
    LinkStack stack = Creat();
    printf("请输入字母序列（以@结束）:\n");
    ch = getchar();
    while (ch != '&' && ch != '@')
    {
        Push(stack, ch);
        ch = getchar();
    }
    if (ch == '@')
    {
        Delete(&stack);
        return 0;
    }
    ch = getchar(); 
    while (ch != '@')
    {
        char e;
        if (empty(stack))
        {
            Delete(&stack);
            return 0;
        }
        Top(stack, &e);
        if (e != ch)
        {
            Delete(&stack);
            return 0;
        }
        Pop(stack, &e);
        ch = getchar();
    }
    int result = empty(stack);
    Delete(&stack);
    return result;
}

int main(){
    if (Judge())
    {
        printf("是回文\n");
}
    else
    {
        printf("不是回文\n");
    }
    return 0;
}