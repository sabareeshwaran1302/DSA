/*
QUEUE IMPLEMENATIONS

*/
#include<stdio.h>

#define MAX 20

typedef enum
{
    FALSE,TRUE
}Bool;

typedef struct
{
    int arr[MAX];
    int front;
    int rear;
}Q;

void init(Q *q)
{
    q->front=0;
    q->rear=0;
}

Bool isempty(Q q)
{
    return q.front==q.rear;
}

Bool isfull(Q q)
{
    return q.rear==MAX;
}

Bool insert(Q *q,int data)
{
    if(isfull(*q))
    {
        return FALSE;
    }

    q->arr[q->rear]=data;
    q->rear++;

    return TRUE;
}

Bool pop(Q *q,int *val)
{
    if(isempty(*q))
    {
        return FALSE;
    }

    *val=q->arr[q->front];
    q->front++;

    return TRUE;
}

Bool peek(Q *q,int *val)
{
    if(isempty(*q))
    {
        return FALSE;
    }

    *val=q->arr[q->front];

    return TRUE;
}

void display(Q q)
{
    if(isempty(q))
    {
        printf("Queue is Empty.");
        return;
    }

    int i=q.front;

    while(i<q.rear)
    {
        printf("%d  ",q.arr[i]);
        i++;
    }
}

int main()
{
    Q q;

    init(&q);

    insert(&q,5);
    insert(&q,8);
    insert(&q,10);
    insert(&q,15);
    insert(&q,20);

    printf("Queue : ");
    display(q);

    int val;

    peek(&q,&val);
    printf("\nValue using peek : %d",val);

    pop(&q,&val);
    printf("\nDeleted value : %d",val);

    printf("\nQueue after deletion : ");
    display(q);

    return 0;
}
/*
DATE:23/07/2026
1.	Validate the following patterns using stacks and queues
i)	w.w             QUEUE
ii)	w.w.w           QUEUE
iii)w.w.w(reverse)  QUEUE+STACK
iv)	w=w(reverse)    STACK

    w.w
*/
Bool checkWW(char ch[])
{
    Q q;
    init(&q);

    int i=0;
    int val;

    while(ch[i]!='.' && ch[i]!='\0')
    {
        insert(&q,ch[i]);
        i++;
    }

    if(ch[i]=='\0')
        return FALSE;

    i++;

    while(ch[i]!='\0')
    {
        if(isempty(q))
            return FALSE;

        pop(&q,&val);

        if(val!=ch[i])
            return FALSE;

        i++;
    }

    if(!isempty(q))
        return FALSE;

    return TRUE;
}

int main()
{
    char ch[MAX];

    printf("Enter w.w : ");
    scanf("%s",ch);

    if(checkWW(ch))
        printf("Valid");
    else
        printf("Invalid");

    return 0;
}

/*
w.w.w QUEUE
*/
Bool checkWWW(char ch[])
{
    Q q1;
    Q q2;

    init(&q1);
    init(&q2);

    int i=0;
    int val;

    while(ch[i]!='.' && ch[i]!='\0')
    {
        insert(&q1,ch[i]);
        insert(&q2,ch[i]);
        i++;
    }

    if(ch[i]=='\0')
        return FALSE;

    i++;

    /* Compare first w with second w */
    while(ch[i]!='.' && ch[i]!='\0')
    {
        if(isempty(q1))
            return FALSE;

        pop(&q1,&val);

        if(val!=ch[i])
            return FALSE;

        i++;
    }

    if(ch[i]=='\0')
        return FALSE;

    if(!isempty(q1))
        return FALSE;

    i++;

    /* Compare first w with third w */
    while(ch[i]!='\0')
    {
        if(isempty(q2))
            return FALSE;

        pop(&q2,&val);

        if(val!=ch[i])
            return FALSE;

        i++;
    }

    if(!isempty(q2))
        return FALSE;

    return TRUE;
}

int main()
{
    char ch[MAX];

    printf("Enter w.w.w : ");
    scanf("%s",ch);

    if(checkWWW(ch))
        printf("Valid");
    else
        printf("Invalid");

    return 0;
}

/*
w.w.w(reverse) → QUEUE + STACK
*/
Bool checkWWWReverse(char ch[])
{
    Q q;
    Stack s;

    init(&q);
    s=createStack();

    int i=0;
    int val;
    char c;

    /* Store first w in both Queue and Stack */
    while(ch[i]!='.' && ch[i]!='\0')
    {
        insert(&q,ch[i]);
        push(&s,ch[i]);
        i++;
    }

    if(ch[i]=='\0')
        return FALSE;

    i++;

    /* Compare first w with second w */
    while(ch[i]!='.' && ch[i]!='\0')
    {
        if(isempty(q))
            return FALSE;

        pop(&q,&val);

        if(val!=ch[i])
            return FALSE;

        i++;
    }

    if(ch[i]=='\0')
        return FALSE;

    if(!isempty(q))
        return FALSE;

    i++;

    /* Compare first w with reverse(w) */
    while(ch[i]!='\0')
    {
        if(isEmpty(s))
            return FALSE;

        pop(&s,&c);

        if(c!=ch[i])
            return FALSE;

        i++;
    }

    if(!isEmpty(s))
        return FALSE;

    return TRUE;
}

int main()
{
    char ch[MAX];

    printf("Enter w.w.w(reverse) : ");
    scanf("%s",ch);

    if(checkWWWReverse(ch))
        printf("Valid");
    else
        printf("Invalid");

    return 0;
}

/*
QUEUE USING LINKED LIST
*/
#include<stdio.h>
#include<malloc.h>

typedef enum
{
    FALSE,TRUE
}Bool;

typedef struct node
{
    int data;
    struct node *next;
}NODE;

typedef struct
{
    NODE *front;
    NODE *rear;
}Q;

void init(Q *q)
{
    q->front=NULL;
    q->rear=NULL;
}

Bool isEmpty(Q q)
{
    return q.front==NULL;
}

Bool insert(Q *q,int data)
{
    NODE *temp=(NODE *)malloc(sizeof(NODE));

    temp->data=data;
    temp->next=NULL;

    if(isEmpty(*q))
    {
        q->front=temp;
        q->rear=temp;
        return TRUE;
    }

    q->rear->next=temp;
    q->rear=temp;

    return TRUE;
}

Bool pop(Q *q,int *val)
{
    if(isEmpty(*q))
        return FALSE;

    NODE *temp=q->front;

    *val=temp->data;
    q->front=q->front->next;

    if(q->front==NULL)
        q->rear=NULL;

    free(temp);

    return TRUE;
}

Bool peek(Q *q,int *val)
{
    if(isEmpty(*q))
        return FALSE;

    *val=q->front->data;
    return TRUE;
}

void display(Q q)
{
    NODE *temp=q.front;

    while(temp)
    {
        printf("%d\t",temp->data);
        temp=temp->next;
    }
}

int main()
{
    Q q;
    int val;

    init(&q);

    insert(&q,10);
    insert(&q,20);
    insert(&q,30);

    printf("Queue : ");
    display(q);

    peek(&q,&val);
    printf("\nPeek : %d",val);

    pop(&q,&val);
    printf("\nDeleted : %d",val);

    printf("\nQueue after Delete : ");
    display(q);

    return 0;
}
