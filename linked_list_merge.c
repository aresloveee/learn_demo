
#include <stdio.h>
#include <stdlib.h>

//定义节点结构体
typedef struct Node
{
    int data;
   struct Node* next;
}Node,*Linklist;
//创建链表
Linklist Creatlist()
{
    Node *head=(Node*)malloc(sizeof(Node));
    if (head==NULL)
    {
        printf("内存分配失败！");
        exit(1);
    }
    head->next=NULL;
    head->data=0;
    return head;
}
//尾插法
void push_back(Linklist head,int data)
{
    Node *p=head;
    while (p->next!=NULL)
    {
        p=p->next;
    }
    p->next=(Node*)malloc(sizeof(Node));
    if (p->next==NULL)
    {
        printf("内存分配失败！");
        exit(1);
    }
    p->next->data=data;
    p->next->next=NULL;
}
//合并
Linklist merge(Linklist head_a,Linklist head_b)
{
    Node*head=(Node*)malloc(sizeof(Node));
    head->next=NULL;
    Node *a=head_a;
    Node *b=head_b;
    while (a->next!=NULL&&b->next!=NULL)
    {
        Node*temp;
       if (a->next->data<=b->next->data)
       {
           //大的节点存储在temp
           temp=a->next;
           a->next=temp->next;
       }
        else
        {
            temp=b->next;
            b->next=temp->next;
        }
        temp->next=head->next;
        head->next=temp;
    }
    while (a->next!=NULL)
    {
        Node*tempa=a->next;
        a->next=tempa->next;
        tempa->next=head->next;
        head->next=tempa;
    }
    while (b->next!=NULL)
    {
        Node*tempb=b->next;
        b->next=tempb->next;
        tempb->next=head->next;
        head->next=tempb;
    }
    free(head_a);
    free(head_b);
    return head;
}
//打印
void printlinklist(Linklist head)
{
    Node*p=head->next;
    while (p!=NULL)
    {
        printf("%d ",p->data);
        p=p->next;
    }
    printf("\n");
}
//释放链表
void freelist(Linklist head)
{

    if (head->next==NULL)
    {
        free(head);
    }
    else
    {
        while (head->next!=NULL)
        {
          Node*temp=head;
            head=head->next;
            free(temp);
        }
        free(head);
    }
}
int main()
{
    Linklist head1=Creatlist();
    Linklist head2=Creatlist();
    push_back(head1,1);
    push_back(head1,3);
    push_back(head1,5);
    push_back(head1,7);
    push_back(head2,2);
    push_back(head2,4);
    push_back(head2,5);
    push_back(head2,8);
    printlinklist(head1);
    printlinklist(head2);
    Linklist head=merge(head1,head2);
    printlinklist(head);
    freelist(head);
    return 0;



}