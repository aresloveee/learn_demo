//
// Created by Zhang on 2026/3/25.
//建立一个按元素值递增次序排列的单链表（允许出现值相同的节点），设计算法删除值重复的节点（即值相同的节点只保留一个）。
#include <stdio.h>
#include <malloc.h>
//链表结构体
typedef struct Node
{
    int data;
    struct Node *next;
} Node,*LinkList;
//创建链表
LinkList CreatList()
{
    Node *head=(Node*)malloc(sizeof(Node));
    if (head==NULL)
    {
        printf("内存分配失败");
    }
    head->next=NULL;
    head->data=0;
    return head;
}
//尾插
void pop_back(LinkList head,int data)
{
    Node *p=head;
    while (p->next!=NULL)
    {
        p=p->next;
    }
    Node *newnode=(Node*)malloc(sizeof(Node));
    newnode->data=data;
    newnode->next=NULL;
    p->next=newnode;
}
//查找重复文件
int find_repeat(LinkList head)
{
    Node *p=head->next;
    int i=1;
    while (p!=NULL&&p->next!=NULL)
    {

        if (p->data==p->next->data)
        {
            return i+1 ;
        }

        p=p->next;
        i++;
    }
    return -1;
}
//删除重复文件
void delete_repeat(LinkList head,int pos)
{

    if(pos == -1) return;
    Node *q=head;
    int i=0;
    while (q->next!=NULL&& i<pos-1)
    {
        i++;
        q=q->next;

    }
    Node *temp=q->next;
   q->next=temp->next;
    free( temp);
}
//打印链表
void printlist(LinkList head)
{
    Node *p=head->next;
    while (p!=NULL)
    {
        printf("%d  ",p->data);
        p=p->next;
    }
}
//主函数
int main()
{
    LinkList head=CreatList();
    pop_back(head,1);
    pop_back(head,6);
    pop_back(head,6);
    pop_back(head,7);
    pop_back(head,8);
    pop_back(head,8);
	printf("去重前");
    printlist( head);
    printf("\n");
    while (1)
    {
        int i=find_repeat(head);
        if (i==-1)
        {
            break;
        }
        delete_repeat(head,i);
    }
	printf("去重后");
    printlist( head);
    Node *temp;
    while (head->next != NULL)
    {
        temp = head->next;
        head->next = temp->next;
        free(temp);
    }
free( head);
return 0;
}
