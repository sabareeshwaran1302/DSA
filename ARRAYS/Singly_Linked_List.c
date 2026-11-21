/*
SINGLY LINKED LIST

1.MAKE NODE AND DISPLAY
2.INSERT AT HEAD
3.INSERT AT TAIL
4.DELETE AT HEAD
5.DELETE AT TAIL
6.INSERT AT GIVEN POSITION
7.DELETE AT GIVEN POSITION

*/
#include<stdio.h>
#include<malloc.h>

typedef struct node
{
    int data;
    struct node *next;
}NODE;

NODE *makeNode(int data)
{
    NODE *temp=(NODE *)malloc(sizeof(NODE));

    temp->data=data;
    temp->next=NULL;

    return temp;
}

void display(NODE *l)
{
    if(l==NULL)
    {
        printf("List is Empty.");
        return;
    }

    while(l)
    {
        printf("%5d",l->data);
        l=l->next;
    }
}

NODE *insertHead(NODE *l,int data)
{
    NODE *temp=makeNode(data);

    temp->next=l;

    return temp;
}

NODE *insertTail(NODE *l,int data)
{
    NODE *temp;
    NODE *p=makeNode(data);

    if(l==NULL)
    {
        return p;
    }

    temp=l;

    while(temp->next)
    {
        temp=temp->next;
    }

    temp->next=p;

    return l;
}

NODE *deleteHead(NODE *l)
{
    if(l==NULL)
    {
        printf("List is empty.");
        return l;
    }

    NODE *temp=l;

    l=l->next;

    free(temp);

    return l;
}

NODE *deleteTail(NODE *l)
{
    if(l==NULL)
    {
        printf("List is empty.");
        return l;
    }

    NODE *p=l;

    if(p->next==NULL) // SINGLE NODE CASE
    {
        free(p);
        return NULL;
    }

    while(p->next->next)
    {
        p=p->next;
    }

    free(p->next);
    p->next=NULL;

    return l;
}

NODE *insertPos(NODE *l,int data,int pos)
{
    if(pos==1)
    {
        l=insertHead(l,data);
        return l;
    }

    NODE *p,*q;
    NODE *temp=makeNode(data);

    int i=1;
 
    p=l;

    while(p!=NULL && i<pos-1)
    {
        p=p->next;
        i++;
    }

    if(p==NULL)
    {
        printf("Invalid Position.");
        free(temp);
        return l;
    }

    q=p->next;

    p->next=temp;
    temp->next=q;

    return l;
}

NODE *deletePos(NODE *l,int pos)
{
    if(pos==1)
    {
        l=deleteHead(l);
        return l;
    }

    NODE *temp,*p;

    temp=l;

    int i=1;

    while(i<pos-1 && temp!=NULL)
    {
        temp=temp->next;
        i++;
    }

    if(temp==NULL || temp->next==NULL)
    {
        printf("Invalid Position.");
        return l;
    }

    p=temp->next;

    temp->next=p->next;

    free(p);

    return l;
}

int main()
{
    NODE *l=NULL;

    int n,i=1,data;

    printf("\nEnter number of elements : \n");
    scanf("%d",&n);

    while(i<=n)
    {
        printf("Enter %d th Element : ",i);
        scanf("%d",&data);

        l=insertTail(l,data);

        i++;
    }

    printf("List after inserting at Tail : ");
    display(l);

    printf("\nEnter Element to insert at HEAD : ");
    scanf("%d",&data);

    l=insertHead(l,data);

    printf("List after inserting at HEAD : ");
    display(l);

    printf("\nEnter Element to insert at TAIL : ");
    scanf("%d",&data);

    l=insertTail(l,data);

    printf("List after inserting at TAIL : ");
    display(l);

    l=deleteHead(l);

    printf("\nList after DELETING at HEAD : ");
    display(l);

    l=deleteTail(l);

    printf("\nList after DELETING at TAIL : ");
    display(l);

    int pos;

    printf("\nEnter Position to INSERT : ");
    scanf("%d",&pos);

    printf("Enter ELEMENT to INSERT : ");
    scanf("%d",&data);

    l=insertPos(l,data,pos);

    printf("List after INSERTING at GIVEN POSITION : ");
    display(l);

    printf("\nEnter Position to DELETE : ");
    scanf("%d",&pos);

    l=deletePos(l,pos);

    printf("List after DELETING at GIVEN POSITION : ");
    display(l);

    return 0;
}
/*
1.	Find whether given list of values 
is in increasing order or not.


*/
#include<stdio.h>
#include<malloc.h>

typedef struct node
{
    int data;
    struct node * next;
} NODE;

void display(NODE *l)
{
    while(l)
    {
        printf("%5d",l->data);
        l = l->next;
    }
}

NODE *makeNode(int data)
{
    NODE *temp = (NODE *) malloc(sizeof(NODE));
    temp->data = data;
    temp->next=NULL;
    return temp;
}

NODE *insertTail(NODE *l, int data)
{
    NODE *temp;
    NODE *p=makeNode(data);

    if(l==NULL)
    {
        return p;
    }

    temp=l;

    while(temp->next)
    {
        temp=temp->next;
    }

    temp->next=p;

    return l;
}

int ascending(NODE *l)
{
    if(l==NULL)
    {
        return 1;
    }

    while(l->next)
    {
        int temp=l->data;
        l=l->next;

        if(l->data<temp)
        {
            return 0;
        }
    }

    return 1;
}

int main()
{
    NODE *l1=NULL;

    int n,data,i=1;

    printf("Enter number of elements : ");
    scanf("%d",&n);

    while(i<=n)
    {
        printf("Enter %d th element : ",i);
        scanf("%d",&data);

        l1=insertTail(l1,data);

        i++;
    }

    printf("\nList 1 : ");
    display(l1);

    printf("\n\n");

    int res=ascending(l1);

    if(res)
    {
        printf("It is in Ascending order\n\n");
    }
    else
    {
        printf("Not in Ascending Order\n\n");
    }

    return 1;
}

/*
2.	Check whether 2 linked lists are 
same or not.
*/
int same(NODE *l1,NODE *l2)
{
    while(l1 && l2)
    {
        if(l1->data != l2->data)
        {
            return 0;
        }

        l1=l1->next;
        l2=l2->next;
    }

    if(l1==NULL && l2==NULL)
        return 1;

    return 0;
}

/*
3.	Create a copy of the 
given linked list

*/
NODE *copy(NODE *l1)
{
    NODE *l2=NULL;

    while(l1)
    {
        l2=insertTail(l2,l1->data);
        l1=l1->next;
    }

    return l2;
}

/*
4.	Concatenate two lists l1 and l2 
in a new list l3.
*/
NODE *concatenate(NODE *l1,NODE *l2)
{
    NODE *l3=NULL;

    while(l1)
    {
        l3=insertTail(l3,l1->data);
        l1=l1->next;
    }

    while(l2)
    {
        l3=insertTail(l3,l2->data);
        l2=l2->next;
    }

    return l3;
}

/*
5.	Find the value of the middle node
of linked list (using two pointers)

USE SLOW AND FAST
MOVE FAST BY 2 NODES
IF FAST IS NULL THEN SLOW POINTS
TO THE MIDDLE NODE
*/
int middleNode(NODE *l)
{
    NODE *slow=l;
    NODE *fast=l;

    while(fast && fast->next)
    {
        slow=slow->next;
        fast=fast->next->next;
    }

    return slow->data;
}

/*
2.	Design a sorted linked list where the 
values are always retained in increasing or 
decreasing order. Write functions for inserting 1 
value at a time, deleting a value if it exists and 
print all the values in ascending or descending order.

Your insort() maintains the list in ascending order:

Input:  50  20  40  10  30


List:
10 → 20 → 30 → 40 → 50

Then descend() reverses the links:

50 → 40 → 30 → 20 → 10
*/
#include<stdio.h>
#include<malloc.h>

typedef struct node
{
    int data;
    struct node *next;
} NODE;

void display(NODE *l)
{
    while(l)
    {
        printf("%5d",l->data);
        l=l->next;
    }
}

NODE *makeNode(int data)
{
    NODE *temp=(NODE *)malloc(sizeof(NODE));

    temp->data=data;
    temp->next=NULL;

    return temp;
}

NODE *insertTail(NODE *l,int data)
{
    if(!l)
    {
        return makeNode(data);
    }

    NODE *t=l;

    while(t->next)
    {
        t=t->next;
    }

    t->next=makeNode(data);

    return l;
}

NODE *insort(NODE *l,int data)
{
    if(!l)
    {
        return makeNode(data);
    }

    if(l->data>data)
    {
        NODE *t=makeNode(data);

        t->next=l;

        return t;
    }

    l->next=insort(l->next,data);

    return l;
}

NODE *delval(NODE *l,int val)
{
    if(l==NULL)
    {
        return l;
    }

    if(l->data==val)
    {
        NODE *temp=l;

        l=l->next;

        free(temp);

        return l;
    }

    NODE *prev=l;
    NODE *curr=l->next;

    while(curr)
    {
        if(curr->data==val)
        {
            prev->next=curr->next;

            free(curr);

            return l;
        }

        prev=curr;
        curr=curr->next;
    }

    return l;
}

NODE *descend(NODE *l)
{
    NODE *prev=NULL;
    NODE *curr=l;
    NODE *next=NULL;

    while(curr)
    {
        next=curr->next;

        curr->next=prev;

        prev=curr;
        curr=next;
    }

    return prev;
}

int main()
{
    NODE *l1=NULL;

    int size,data;

    printf("Enter Number of Elements in List : ");
    scanf("%d",&size);

    for(int i=0;i<size;i++)
    {
        printf("Enter %d Element : ",i+1);
        scanf("%d",&data);

        l1=insort(l1,data);
    }

    printf("\nAscending Order : ");
    display(l1);

    printf("\n\nEnter the Element to Insert : ");
    int num;
    scanf("%d",&num);

    l1=insort(l1,num);

    printf("After Insertion : ");
    display(l1);

    printf("\n\nEnter the Element to Delete : ");
    scanf("%d",&num);

    l1=delval(l1,num);

    printf("After Deletion : ");
    display(l1);

    printf("\n\nDescending Order : ");

    l1=descend(l1);

    display(l1);

    printf("\n");

    return 0;
}

/*
3.	Store a polynomial in a linked list where
the two terms- coefficient and exponents are stored
 in decreasing order of the exponents. 
 Write functions for inserting new term without 
 duplication, multiplication by scalar, 
 function to add two polynomials and returning the 
 resulting polynomial.

*/
#include<stdio.h>
#include<malloc.h>

typedef struct node
{
    int coeff;
    int exp;
    struct node *next;
}NODE;

NODE *makeNode(int coeff,int exp)
{
    NODE *temp=(NODE *)malloc(sizeof(NODE));

    temp->coeff=coeff;
    temp->exp=exp;
    temp->next=NULL;

    return temp;
}

void display(NODE *l)
{
    if(l==NULL)
    {
        printf("Polynomial is Empty.");
        return;
    }

    while(l)
    {
        printf("%dx^%d",l->coeff,l->exp);

        if(l->next)
        {
            printf(" + ");
        }

        l=l->next;
    }
}

NODE *insertTerm(NODE *l,int coeff,int exp)
{
    if(coeff==0)
    {
        return l;
    }

    if(l==NULL)
    {
        return makeNode(coeff,exp);
    }

    if(l->exp==exp)
    {
        l->coeff=l->coeff+coeff;
        return l;
    }

    if(l->exp<exp)
    {
        NODE *temp=makeNode(coeff,exp);

        temp->next=l;

        return temp;
    }

    NODE *p=l;

    while(p->next && p->next->exp>exp)
    {
        p=p->next;
    }

    if(p->next && p->next->exp==exp)
    {
        p->next->coeff=p->next->coeff+coeff;
        return l;
    }

    NODE *temp=makeNode(coeff,exp);

    temp->next=p->next;
    p->next=temp;

    return l;
}

NODE *multiplyScalar(NODE *l,int scalar)
{
    NODE *p=l;

    while(p)
    {
        p->coeff=p->coeff*scalar;
        p=p->next;
    }

    return l;
}

NODE *addPoly(NODE *l1,NODE *l2)
{
    NODE *l3=NULL;

    while(l1)
    {
        l3=insertTerm(l3,l1->coeff,l1->exp);
        l1=l1->next;
    }

    while(l2)
    {
        l3=insertTerm(l3,l2->coeff,l2->exp);
        l2=l2->next;
    }

    return l3;
}

int main()
{
    NODE *l1=NULL;
    NODE *l2=NULL;
    NODE *l3=NULL;

    int n,coeff,exp;
    int scalar;

    printf("Enter Number of Terms in Polynomial 1 : ");
    scanf("%d",&n);

    for(int i=0;i<n;i++)
    {
        printf("Enter Coefficient : ");
        scanf("%d",&coeff);

        printf("Enter Exponent : ");
        scanf("%d",&exp);

        l1=insertTerm(l1,coeff,exp);
    }

    printf("\nPolynomial 1 : ");
    display(l1);

    printf("\n\nEnter Number of Terms in Polynomial 2 : ");
    scanf("%d",&n);

    for(int i=0;i<n;i++)
    {
        printf("Enter Coefficient : ");
        scanf("%d",&coeff);

        printf("Enter Exponent : ");
        scanf("%d",&exp);

        l2=insertTerm(l2,coeff,exp);
    }

    printf("\nPolynomial 2 : ");
    display(l2);

    printf("\n\nEnter Scalar : ");
    scanf("%d",&scalar);

    l1=multiplyScalar(l1,scalar);

    printf("\nPolynomial 1 after Scalar Multiplication : ");
    display(l1);

    l3=addPoly(l1,l2);

    printf("\n\nResultant Polynomial : ");
    display(l3);

    printf("\n");

    return 0;
}

/*
5.	A linked list has a large number stored 
as 2 digits per node (1 digit in the first node 
for odd number of digits) find the number represented 
by the linked list.

*/
#include<stdio.h>
#include<malloc.h>

typedef struct node
{
    int data;
    struct node *next;
}NODE;

NODE *makeNode(int data)
{
    NODE *temp=(NODE *)malloc(sizeof(NODE));

    temp->data=data;
    temp->next=NULL;

    return temp;
}

NODE *insertTail(NODE *l,int data)
{
    if(l==NULL)
    {
        return makeNode(data);
    }

    NODE *t=l;

    while(t->next)
    {
        t=t->next;
    }

    t->next=makeNode(data);

    return l;
}

void display(NODE *l)
{
    while(l)
    {
        printf("%02d ",l->data);
        l=l->next;
    }
}

long long getNumber(NODE *l)
{
    if(l==NULL)
    {
        return 0;
    }

    long long num=0;

    num=l->data;

    l=l->next;

    while(l)
    {
        num=num*100+l->data;
        l=l->next;
    }

    return num;
}

int main()
{
    NODE *l=NULL;

    int n,data;

    printf("Enter Number of Nodes : ");
    scanf("%d",&n);

    for(int i=0;i<n;i++)
    {
        printf("Enter %d Node (2 digits): ",i+1);
        scanf("%d",&data);

        l=insertTail(l,data);
    }

    printf("\nLinked List : ");
    display(l);

    printf("\n\nNumber represented by Linked List : %lld\n",
           getNumber(l));

    return 0;
}