/*
CIRCULAR LINKED LIST

1.	Design a circular linked list by inserting 
one value at a time next to the current value. 
Write functions for searching, printing 
predecessor and successor node, count of values
 in linked list and to reverse the linked list.

*/

#include<stdio.h>
#include<malloc.h>

typedef struct node
{
    int data;
    struct node *next;
}NODE;

NODE *cir_makeNode(int data)
{
    NODE *temp=(NODE *)malloc(sizeof(NODE));

    temp->data=data;
    temp->next=temp;

    return temp;
}

void display(NODE *l)
{
    if(l==NULL)
    {
        printf("List is Empty.");
        return;
    }

    NODE *temp=l;

    do
    {
        printf("%5d",temp->data);
        temp=temp->next;
    }while(temp!=l);
}

NODE *insertHead(NODE *l,int data)
{
    NODE *temp=cir_makeNode(data);

    if(l==NULL)
    {
        return temp;
    }

    NODE *t=l;

    while(t->next!=l)
    {
        t=t->next;
    }

    temp->next=l;
    t->next=temp;

    return temp;
}

NODE *insertTail(NODE *l,int data)
{
    NODE *temp=cir_makeNode(data);

    if(l==NULL)
    {
        return temp;
    }

    NODE *t=l;

    while(t->next!=l)
    {
        t=t->next;
    }

    t->next=temp;
    temp->next=l;

    return l;
}

NODE *deleteHead(NODE *l)
{
    if(l==NULL)
    {
        printf("List is Empty.");
        return l;
    }

    if(l->next==l) // SINGLE NODE CASE
    {
        free(l);
        return NULL;
    }

    NODE *t=l;

    while(t->next!=l)
    {
        t=t->next;
    }

    NODE *temp=l;

    l=l->next;
    t->next=l;

    free(temp);

    return l;
}

NODE *deleteTail(NODE *l)
{
    if(l==NULL)
    {
        printf("List is Empty.");
        return l;
    }

    if(l->next==l) // SINGLE NODE CASE
    {
        free(l);
        return NULL;
    }

    NODE *t=l;

    while(t->next->next!=l)
    {
        t=t->next;
    }

    free(t->next);
    t->next=l;

    return l;
}

NODE *insertPos(NODE *l,int data,int pos)
{
    if(pos==1)
    {
        return insertHead(l,data);
    }

    if(l==NULL)
    {
        printf("Invalid Position.");
        return l;
    }

    NODE *p=l;
    int i=1;

    while(p->next!=l && i<pos-1)
    {
        p=p->next;
        i++;
    }

    if(i!=pos-1)
    {
        printf("Invalid Position.");
        return l;
    }

    NODE *temp=cir_makeNode(data);

    temp->next=p->next;
    p->next=temp;

    return l;
}

NODE *deletePos(NODE *l,int pos)
{
    if(l==NULL)
    {
        printf("List is Empty.");
        return l;
    }

    if(pos==1)
    {
        return deleteHead(l);
    }

    NODE *p=l;
    int i=1;

    while(p->next!=l && i<pos-1)
    {
        p=p->next;
        i++;
    }

    if(i!=pos-1 || p->next==l)
    {
        printf("Invalid Position.");
        return l;
    }

    NODE *temp=p->next;

    p->next=temp->next;

    free(temp);

    return l;
}

void searchval(NODE *l,int n)
{
    if(l==NULL)
    {
        printf("List is Empty.");
        return;
    }

    NODE *t=l;
    int ind=1;

    do
    {
        if(t->data==n)
        {
            printf("\nElement found at %d.\n",ind);
            return;
        }

        t=t->next;
        ind++;

    }while(t!=l);

    printf("\nElement NOT Found.\n");
}

void predecessorSuccessor(NODE *l,int n)
{
    if(l==NULL)
    {
        printf("List is Empty.");
        return;
    }

    NODE *last=l;

    while(last->next!=l)
    {
        last=last->next;
    }

    NODE *prev=last;
    NODE *curr=l;

    do
    {
        if(curr->data==n)
        {
            printf("\nPredecessor of %d is %d.\n",
                   n,prev->data);

            printf("Successor of %d is %d.\n",
                   n,curr->next->data);

            return;
        }

        prev=curr;
        curr=curr->next;

    }while(curr!=l);

    printf("\nElement is NOT in List.\n");
}

void count(NODE *l)
{
    int count=0;

    if(l==NULL)
    {
        printf("Count = 0.");
        return;
    }

    NODE *temp=l;

    do
    {
        count++;
        temp=temp->next;

    }while(temp!=l);

    printf("Count = %d.",count);
}

NODE *reverse(NODE *l)
{
    if(l==NULL || l->next==l)
    {
        return l;
    }

    NODE *prev=NULL;
    NODE *curr=l;
    NODE *next=NULL;

    do
    {
        next=curr->next;
        curr->next=prev;
        prev=curr;
        curr=next;

    }while(curr!=l);

    l->next=prev;

    return prev;
}

int main()
{
    NODE *l1=NULL;

    int size,data;
    int i=0;

    printf("Enter Number of Elements in List : ");
    scanf("%d",&size);

    while(i<size)
    {
        printf("Enter %d Element : ",i+1);
        scanf("%d",&data);

        l1=insertTail(l1,data);

        i++;
    }

    printf("\nCircular Linked List : ");
    display(l1);

    printf("\n\nEnter Element to insert at HEAD : ");
    scanf("%d",&data);

    l1=insertHead(l1,data);

    printf("List after inserting at HEAD : ");
    display(l1);

    printf("\n\nEnter Element to insert at TAIL : ");
    scanf("%d",&data);

    l1=insertTail(l1,data);

    printf("List after inserting at TAIL : ");
    display(l1);

    l1=deleteHead(l1);

    printf("\n\nList after DELETING at HEAD : ");
    display(l1);

    l1=deleteTail(l1);

    printf("\nList after DELETING at TAIL : ");
    display(l1);

    int pos;

    printf("\n\nEnter Position to INSERT : ");
    scanf("%d",&pos);

    printf("Enter ELEMENT to INSERT : ");
    scanf("%d",&data);

    l1=insertPos(l1,data,pos);

    printf("List after INSERTING at GIVEN POSITION : ");
    display(l1);

    printf("\n\nEnter Position to DELETE : ");
    scanf("%d",&pos);

    l1=deletePos(l1,pos);

    printf("List after DELETING at GIVEN POSITION : ");
    display(l1);

    printf("\n\nEnter Number to Search : ");
    scanf("%d",&data);

    searchval(l1,data);

    printf("\n\nEnter Element to find Predecessor and Successor : ");
    scanf("%d",&data);

    predecessorSuccessor(l1,data);

    printf("\n\n");
    count(l1);

    l1=reverse(l1);

    printf("\n\nReversal of Given List : ");
    display(l1);

    printf("\n\n");

    return 0;
}

/*

*/
  