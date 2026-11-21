/*
DOUBLY LINKED LIST IMPLEMENTATIONS 
*/
#include<stdio.h>
#include<malloc.h>

typedef struct node
{
    int data;
    struct node *prev;
    struct node *next;
}NODE;

NODE *makeNode(int data)
{
    NODE *temp=(NODE *)malloc(sizeof(NODE));

    temp->data=data;
    temp->prev=NULL;
    temp->next=NULL;

    return temp;
}

void displayForward(NODE *l)
{
    while(l)
    {
        printf("%5d",l->data);
        l=l->next;
    }
}

void displayBackward(NODE *l)
{
    if(l==NULL)
        return;

    NODE *t=l;

    while(t->next)
    {
        t=t->next;
    }

    while(t)
    {
        printf("%5d",t->data);
        t=t->prev;
    }
}

NODE *insertHead(NODE *l,int data)
{
    NODE *temp=makeNode(data);

    if(l==NULL)
        return temp;

    temp->next=l;
    l->prev=temp;

    return temp;
}

NODE *insertTail(NODE *l,int data)
{
    NODE *temp=makeNode(data);

    if(l==NULL)
        return temp;

    NODE *t=l;

    while(t->next)
    {
        t=t->next;
    }

    t->next=temp;
    temp->prev=t;

    return l;
}

NODE *insertAfter(NODE *l,int val,int data)
{
    if(l==NULL)
        return l;

    NODE *t=l;

    while(t && t->data!=val)
    {
        t=t->next;
    }

    if(t==NULL)
        return l;

    NODE *temp=makeNode(data);

    temp->next=t->next;
    temp->prev=t;

    if(t->next)
        t->next->prev=temp;

    t->next=temp;

    return l;
}

NODE *deleteHead(NODE *l)
{
    if(l==NULL)
        return NULL;

    NODE *temp=l;

    l=l->next;

    if(l)
        l->prev=NULL;

    free(temp);

    return l;
}

NODE *deleteTail(NODE *l)
{
    if(l==NULL)
        return NULL;

    NODE *t=l;

    while(t->next)
    {
        t=t->next;
    }

    if(t->prev)
    {
        t->prev->next=NULL;
    }
    else
    {
        l=NULL;
    }

    free(t);

    return l;
}

NODE *deleteVal(NODE *l,int val)
{
    if(l==NULL)
        return NULL;

    NODE *t=l;

    while(t && t->data!=val)
    {
        t=t->next;
    }

    if(t==NULL)
        return l;

    if(t->prev)
        t->prev->next=t->next;
    else
        l=t->next;

    if(t->next)
        t->next->prev=t->prev;

    free(t);

    return l;
}

int search(NODE *l,int val)
{
    int pos=1;

    while(l)
    {
        if(l->data==val)
            return pos;

        l=l->next;
        pos++;
    }

    return -1;
}

int count(NODE *l)
{
    int count=0;

    while(l)
    {
        count++;
        l=l->next;
    }

    return count;
}

NODE *reverse(NODE *l)
{
    if(l==NULL || l->next==NULL)
        return l;

    NODE *curr=l;
    NODE *temp=NULL;

    while(curr)
    {
        temp=curr->prev;
        curr->prev=curr->next;
        curr->next=temp;

        curr=curr->prev;
    }

    if(temp)
        l=temp->prev;

    return l;
}

int main()
{
    NODE *l=NULL;
    int data,val;

    l=insertTail(l,10);
    l=insertTail(l,20);
    l=insertTail(l,30);

    printf("Forward : ");
    displayForward(l);

    printf("\nBackward : ");
    displayBackward(l);

    printf("\n\nEnter Element to Insert After : ");
    scanf("%d",&val);

    printf("Enter Element : ");
    scanf("%d",&data);

    l=insertAfter(l,val,data);

    printf("\nAfter Insertion : ");
    displayForward(l);

    printf("\n\nEnter Element to Delete : ");
    scanf("%d",&val);

    l=deleteVal(l,val);

    printf("\nAfter Deletion : ");
    displayForward(l);

    printf("\n\nCount = %d",count(l));

    return 0;
}