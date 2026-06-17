//
// Created by Zhang on 2026/4/2.
//设编号为1,2,…,n的n个人按顺时针方向围坐一圈，每人持有一个密码（正整数）。
//一开始任选一个整数作为报数上限值m，从第一个人开始顺时针方向自1开始顺序报数，
//报到m时停止报数。报m的人出列，将他的密码作为新的m值，从他在顺时针方向上的下一个人开始重新从1报数，
//如此下去，直至所有人全部出列为止。试设计一个程序，求出出列顺序。
#include <stdio.h>
#include <stdlib.h>
//循环链表结构体
typedef struct Node
{
    int data;
    int passwd;
    struct Node *next;

} Node ,*List;
//创建链表
List CreatList()
{
    Node *head=(Node*)malloc(sizeof(Node));
    if (head==NULL)
    {
        printf("内存分配失败！");
        exit(1);
    }
    head->data=0;
    head->passwd=0;
    head->next=head;
    return head;
}
//尾插法
void push_back(List head,int data,int passwd)
{
    Node *p=head;
    Node*newNode=(Node*)malloc(sizeof(Node));
    if (newNode == NULL)
    {
        printf("内存分配失败！");
        exit(1);
    }
   while(p->next!=head)
    {
        p=p->next;
    }
    newNode->data=data;
    newNode->passwd=passwd;
    p->next=newNode;
    newNode->next=head;
}
//建立约瑟夫环
void creatring(List head)
{
    int n;
    printf("请输入人数:");
    scanf("%d",&n);
    printf("人数为：%d",n);
    printf("\n");
    int passwd;
    for (int i=1;i<=n;i++)
    {
        printf("请输入第%d人的密码！",i);
        scanf("%d",&passwd);
        push_back(head,i,passwd);
    }
}
void ring(List head,int* ptr)
{
    int j=0;
    Node* arr[100000];
    Node* p=head;
    Node* q;
    while (1)
    {

        for (int i=0;i<*ptr-1;i++)
        {
            p=p->next;
            if (p==head)
            {
                p=p->next;
            }
        }
        if (p->next==head)
        {
            p=p->next;
        }
        q=p->next;
        *ptr=q->passwd;
        p->next=q->next;
        arr[j]=q;
        j++;
        if (head->next==head)
        {
        break;
        }
        if (p->next==head)
        {
            p=p->next;
        }
    }
    for (int t=0;t<j;t++)
    {
        printf("出列顺序为%d",arr[t]->data);
        printf("\n");
    }
    for (int t=0;t<j;t++)
    {
        free(arr[t]);
    }
}
//打印链表
void printList(List head)
{

    if (head==NULL|| head->next == head)
    {
        printf("链表为空！");
    }
    Node *p=head->next;
    while (p!=head)
    {
        printf("编号：%2d\t密码：%d",p->data,p->passwd);
        p=p->next;
        printf("\n");
    }

}
//销毁链表
List delete(List head)
{
    if (head==NULL)
    {
        printf("链表已经为空！");
        return NULL;
    }
    Node *q,*p;
    p=head->next;
    while (p!=head)
    {
        q=p;
        p=p->next;
        free(q);
    }
    free(head);
    return NULL;
}
int main()
{
    List head = CreatList();
    creatring(head);
    printList(head);
    int m;
    int* ptr=&m;
    printf("请输入初始报数上限值:");
    scanf("%d",&m);
    printf("初始报数上限值为%d",m);
    printf("\n");
    ring(head,ptr);
    head=delete(head);
    return 0;
}
