/*
STACK
1.	Generate n random integers and 
push the odd numbers into stack1 
and even numbers into stack2.
 Print stack1 and stack2 by 
 copying out the entire structure.

*/
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 100

typedef enum {FALSE, TRUE} Bool;

typedef struct
{
    int val[MAX_SIZE];
    int top;
} Stack;

Stack createStack()
{
    Stack s;
    s.top=0;
    return s;
}

Bool isEmpty(Stack s)
{
    return s.top==0;
}

Bool isFull(Stack s)
{
    return s.top==MAX_SIZE-1;
}

Bool push(Stack *s,int val)
{
    if(isFull(*s))
    {
        return FALSE;
    }

    s->top=s->top+1;
    s->val[s->top]=val;

    return TRUE;
}


Bool pop(Stack *s,int *val)
{
    if(isEmpty(*s))
    {
        return FALSE;
    }

    *val=s->val[s->top];
    s->top=s->top-1;

    return TRUE;
}

int peek(Stack s)
{
    if(isEmpty(s))
    {
        return -9999;
    }

    return s.val[s.top];
}

int main()
{
    Stack s1;
    Stack s2;

    s1=createStack();
    s2=createStack();

    int size;
    int n;

    printf("Enter Number of Elements to Generate : ");
    scanf("%d",&size);

    for(int i=0;i<size;i++)
    {
        n=rand()%100;

        if(n%2==0)
        {
            if(push(&s1,n)==FALSE)
            {
                printf("Stack Overflow\n");
            }
        }
        else
        {
            if(push(&s2,n)==FALSE)
            {
                printf("Stack Overflow\n");
            }
        }
    }

    int num1;

    printf("\n\nPrinting Even Elements : \n");

    while(isEmpty(s1)!=TRUE)
    {
        pop(&s1,&num1);
        printf("%d\t",num1);
    }

    int num2;

    printf("\n\nPrinting Odd Elements : \n");

    while(isEmpty(s2)!=TRUE)
    {
        pop(&s2,&num2);
        printf("%d\t",num2);
    }

    return 0;
}

/*
2.	Create a character array. 
Read a string from keyboard and 
print the reverse using stack.
*/
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 100

typedef enum {FALSE, TRUE} Bool;

typedef struct
{
    char val[MAX_SIZE];
    int top;
} Stack;

Stack createStack()
{
    Stack s;
    s.top=0;
    return s;
}

Bool isEmpty(Stack s)
{
    return s.top==0;
}

Bool isFull(Stack s)
{
    return s.top==MAX_SIZE-1;
}

Bool push(Stack *s,char val)
{
    if(isFull(*s))
        return FALSE;

    s->top=s->top+1;
    s->val[s->top]=val;

    return TRUE;
}

Bool pop(Stack *s,char *val)
{
    if(isEmpty(*s))
        return FALSE;

    *val=s->val[s->top];
    s->top=s->top-1;

    return TRUE;
}

char peek(Stack s)
{
    if(isEmpty(s))
        return '\0';

    return s.val[s.top];
}

int main()
{
    Stack s1;
    s1=createStack();

    char arr[MAX_SIZE];

    printf("Enter the string : ");
    scanf("%s",arr);

    int i=0;

    while(arr[i]!='\0')
    {
        push(&s1,arr[i]);
        i++;
    }

    printf("\n\nPrinting Reverse of the Given String : \n");

    char val;

    while(isEmpty(s1)!=TRUE)
    {
        pop(&s1,&val);
        printf("%c",val);
    }

    return 0;
}

/*
3.	Read a sequence of open and close brackets 
using a char stack. 
Check whether the given stream of
 brackets is balanced or not.
*/
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 100

typedef enum {FALSE, TRUE} Bool;

typedef struct
{
    char val[MAX_SIZE];
    int top;
} Stack;

Stack createStack()
{
    Stack s;
    s.top=0;
    return s;
}

Bool isEmpty(Stack s)
{
    return s.top==0;
}

Bool isFull(Stack s)
{
    return s.top==MAX_SIZE-1;
}

Bool push(Stack *s,char val)
{
    if(isFull(*s))
        return FALSE;

    s->top=s->top+1;
    s->val[s->top]=val;

    return TRUE;
}

Bool pop(Stack *s,char *val)
{
    if(isEmpty(*s))
        return FALSE;

    *val=s->val[s->top];
    s->top=s->top-1;

    return TRUE;
}

int peek(Stack s)
{
    if(isEmpty(s))
        return -9999;

    return s.val[s.top];
}

Bool isValid(char arr[])
{
    Stack s=createStack();

    int i=0;
    char ch;

    while(arr[i]!='\0')
    {
        if(arr[i]=='(')
        {
            push(&s,arr[i]);
        }
        else if(arr[i]==')')
        {
            if(isEmpty(s))
            {
                return FALSE;
            }

            pop(&s,&ch);
        }

        i++;
    }

    if(isEmpty(s))
        return TRUE;

    return FALSE;
}

int main()
{
    char arr[MAX_SIZE];

    printf("Enter the string : ");
    scanf("%s",arr);

    if(isValid(arr))
        printf("\nValid Sequence\n");
    else
        printf("\nInvalid Sequence\n");

    return 0;
}

/*
4.	Check whether a string is 
in the form w.w(reverse).
*/
Bool checkReverse(char ch[])
{
    Stack s1=createStack();

    int i=0;
    char c;

    while(ch[i]!='.' && ch[i]!='\0')
    //FOR W=WREVERSE 
    //while(ch[i]!='=' && ch[i]!='\0')
    {
        push(&s1,ch[i]);
        i++;
    }

    if(ch[i]=='\0')
    {
        return FALSE;
    }

    i++;

    while(ch[i]!='\0')
    {
        if(isEmpty(s1))
        {
            return FALSE;
        }

        pop(&s1,&c);

        if(c!=ch[i])
        {
            return FALSE;
        }

        i++;
    }

    if(!isEmpty(s1))
    {
        return FALSE;
    }

    return TRUE;
}

int main()
{
    char ch[MAX_SIZE];

    printf("Enter Sequence in w.w(reverse) format : ");
    scanf("%s",ch);

    if(checkReverse(ch))
    {
        printf("\nValid\n");
    }
    else
    {
        printf("\nInvalid\n");
    }

    return 0;
}

/*
STACK USING LINKED LIST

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

NODE *makeNode(int data)
{
    NODE *temp=(NODE *)malloc(sizeof(NODE));
    temp->data=data;
    temp->next=NULL;
    return temp;
}

Bool isEmpty(NODE *top)
{
    return top==NULL;
}

NODE *push(NODE *top,int data)
{
    NODE *temp=makeNode(data);
    temp->next=top;
    return temp;
}

NODE *pop(NODE *top,int *val)
{
    if(isEmpty(top))
        return NULL;

    NODE *temp=top;
    *val=top->data;
    top=top->next;

    free(temp);

    return top;
}

Bool peek(NODE *top,int *val)
{
    if(isEmpty(top))
        return FALSE;

    *val=top->data;
    return TRUE;
}

void display(NODE *top)
{
    while(top)
    {
        printf("%d\t",top->data);
        top=top->next;
    }
}

int main()
{
    NODE *top=NULL;
    int val;

    top=push(top,10);
    top=push(top,20);
    top=push(top,30);

    printf("Stack : ");
    display(top);

    peek(top,&val);
    printf("\nPeek : %d",val);

    top=pop(top,&val);
    printf("\nPopped : %d",val);

    printf("\nStack after Pop : ");
    display(top);

    return 0;
}

/*
Stack using Queue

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

Bool isEmpty(Q q)
{
    return q.front==q.rear;
}

Bool isFull(Q q)
{
    return q.rear==MAX;
}

Bool insert(Q *q,int data)
{
    if(isFull(*q))
        return FALSE;

    q->arr[q->rear]=data;
    q->rear++;

    return TRUE;
}

Bool pop(Q *q,int *val)
{
    if(isEmpty(*q))
        return FALSE;

    *val=q->arr[q->front];
    q->front++;

    return TRUE;
}

void rotate(Q *q)
{
    int size=q->rear-q->front;
    int val;

    for(int i=0;i<size-1;i++)
    {
        pop(q,&val);
        insert(q,val);
    }
}

Bool push(Q *q,int data)
{
    if(!insert(q,data))
        return FALSE;

    rotate(q);

    return TRUE;
}

void display(Q q)
{
    for(int i=q.front;i<q.rear;i++)
    {
        printf("%d\t",q.arr[i]);
    }
}

int main()
{
    Q q;
    int val;

    init(&q);

    push(&q,10);
    push(&q,20);
    push(&q,30);

    printf("Stack : ");
    display(q);

    pop(&q,&val);

    printf("\nPopped : %d",val);

    printf("\nStack after Pop : ");
    display(q);

    return 0;
}

/*
3.	Validate the function call and 
return sequence. 
Any uppercase letter is the function call 
and lowercase letter is the return of
 the function.

Basic idea
Uppercase → function is called → push()
Lowercase → function returns → pop()

Because function calls follow LIFO order, a stack is perfect.
ABCcba

A → push
B → push
C → push

c → pop C ✓
b → pop B ✓
a → pop A ✓
*/
#include<stdio.h>
#define MAX 100

typedef enum
{
    FALSE,TRUE
}Bool;

typedef struct
{
    char arr[MAX];
    int top;
}Stack;

Stack init()
{
    Stack s;
    s.top=0;
    return s;
}

Bool isEmpty(Stack s)
{
    return s.top==0;
}

Bool isFull(Stack s)
{
    return s.top==MAX-1;
}

Bool push(Stack *s,char data)
{
    if(isFull(*s))
        return FALSE;

    s->top++;
    s->arr[s->top]=data;

    return TRUE;
}

Bool pop(Stack *s,char *data)
{
    if(isEmpty(*s))
        return FALSE;

    *data=s->arr[s->top];
    s->top--;

    return TRUE;
}

Bool validate(char str[])
{
    Stack s=init();
    int i=0;
    char c;

    while(str[i]!='\0')
    {
        if(str[i]>='A' && str[i]<='Z')
        {
            push(&s,str[i]);
        }
        else
        {
            if(isEmpty(s))
                return FALSE;

            pop(&s,&c);

            if(c+32!=str[i])
                return FALSE;
        }

        i++;
    }

    if(isEmpty(s))
        return TRUE;

    return FALSE;
}

int main()
{
    char str[MAX];

    printf("Enter Function Call and Return Sequence : ");
    scanf("%s",str);

    if(validate(str))
        printf("\nValid Sequence.");
    else
        printf("\nInvalid Sequence.");

    return 0;
}

/*
4.	Consider any postfix expression 
with binary operators and evaluate it.

Basic idea

For a postfix expression:

23+5*

Read from left to right:

Operand → push
Operator → pop two operands, perform operation, push result

Example:

2 3 + 5 *

Step-by-step:

2 → push
3 → push


+ → pop 3 and 2
    2 + 3 = 5
    push 5


5 → push


* → pop 5 and 5
    5 * 5 = 25

Answer:

25

*/
#include<stdio.h>
#include<stdlib.h>
#define MAX 100

typedef enum
{
    FALSE,TRUE
}Bool;

typedef struct
{
    int val[MAX];
    int top;
}Stack;

Stack createStack()
{
    Stack s;
    s.top=0;
    return s;
}

Bool isEmpty(Stack s)
{
    return s.top==0;
}

Bool isFull(Stack s)
{
    return s.top==MAX-1;
}

Bool push(Stack *s,int val)
{
    if(isFull(*s))
        return FALSE;

    s->top++;
    s->val[s->top]=val;

    return TRUE;
}

Bool pop(Stack *s,int *val)
{
    if(isEmpty(*s))
        return FALSE;

    *val=s->val[s->top];
    s->top--;

    return TRUE;
}

int evaluate(char exp[])
{
    Stack s=createStack();
    int i=0;
    int a,b,result;

    while(exp[i]!='\0')
    {
        if(exp[i]>='0' && exp[i]<='9')
        {
            push(&s,exp[i]-'0');
        }
        else
        {
            pop(&s,&b);
            pop(&s,&a);

            if(exp[i]=='+')
                result=a+b;

            else if(exp[i]=='-')
                result=a-b;

            else if(exp[i]=='*')
                result=a*b;

            else if(exp[i]=='/')
                result=a/b;

            push(&s,result);
        }

        i++;
    }

    pop(&s,&result);

    return result;
}

int main()
{
    char exp[MAX];

    printf("Enter Postfix Expression : ");
    scanf("%s",exp);

    printf("\nResult = %d",evaluate(exp));

    return 0;
}

/*
Infix to Postfix using Stack
Basic idea

In infix, the operator is between operands:

A+B

In postfix, the operator comes after operands:

AB+

For example:

A+B*C

becomes:

ABC*+
Rules

While scanning the infix expression from left to right:

Operand → directly add to postfix.
( → push into stack.
) → pop until ( is found.
Operator → pop higher/equal precedence operators from stack, then push current operator.
After scanning → pop all remaining operators.
Operator precedence
^       → highest
* / %
+ -

*/
#include<stdio.h>
#define MAX 100

typedef enum
{
    FALSE,TRUE
}Bool;

typedef struct
{
    char val[MAX];
    int top;
}Stack;

Stack createStack()
{
    Stack s;
    s.top=0;
    return s;
}

Bool isEmpty(Stack s)
{
    return s.top==0;
}

Bool isFull(Stack s)
{
    return s.top==MAX-1;
}

Bool push(Stack *s,char val)
{
    if(isFull(*s))
        return FALSE;

    s->top++;
    s->val[s->top]=val;

    return TRUE;
}

Bool pop(Stack *s,char *val)
{
    if(isEmpty(*s))
        return FALSE;

    *val=s->val[s->top];
    s->top--;

    return TRUE;
}

char peek(Stack s)
{
    if(isEmpty(s))
        return '\0';

    return s.val[s.top];
}

int precedence(char c)
{
    if(c=='^')
        return 3;

    if(c=='*' || c=='/' || c=='%')
        return 2;

    if(c=='+' || c=='-')
        return 1;

    return 0;
}

void infixToPostfix(char infix[],char postfix[])
{
    Stack s=createStack();
    int i=0,j=0;
    char c;

    while(infix[i]!='\0')
    {
        c=infix[i];

        if((c>='A' && c<='Z') ||
           (c>='a' && c<='z') ||
           (c>='0' && c<='9'))
        {
            postfix[j]=c;
            j++;
        }
        else if(c=='(')
        {
            push(&s,c);
        }
        else if(c==')')
        {
            while(peek(s)!='(')
            {
                pop(&s,&c);
                postfix[j]=c;
                j++;
            }

            pop(&s,&c);
        }
        else
        {
            while(!isEmpty(s) &&
                  peek(s)!='(' &&
                  precedence(peek(s))>=precedence(c))
//If the operator already in the 
//stack has higher or equal priority
// than the current operator, remove  
//it from the stack and put it into postfix.                  
            {
                pop(&s,&c);
                postfix[j]=c;
                j++;
            }

            push(&s,infix[i]);
        }

        i++;
    }

    while(!isEmpty(s))
    {
        pop(&s,&c);
        postfix[j]=c;
        j++;
    }

    postfix[j]='\0';
}

int main()
{
    char infix[MAX];
    char postfix[MAX];

    printf("Enter Infix Expression : ");
    scanf("%s",infix);

    infixToPostfix(infix,postfix);

    printf("\nPostfix Expression : %s",postfix);

    return 0;
}
/*
4.	Use a linked stack to evaluate 
any postfix expression of the form
 where every digit is an operand and
 every symbol is a binary operator.

 Postfix to infix but using LINKED STACK 
*/

#include <iostream>
#include <string>
using namespace std;

typedef struct node
{
    string data;
    struct node *next;
}NODE;

NODE *makeNode(string data)
{
    NODE *temp=new NODE;

    temp->data=data;
    temp->next=NULL;

    return temp;
}

bool isEmpty(NODE *top)
{
    return top==NULL;
}

NODE *push(NODE *top,string data)
{
    NODE *temp=makeNode(data);

    temp->next=top;

    return temp;
}

NODE *pop(NODE *top,string *data)
{
    if(isEmpty(top))
        return NULL;

    NODE *temp=top;

    *data=top->data;
    top=top->next;

    delete temp;

    return top;
}

string postfixToInfix(string exp)
{
    NODE *top=NULL;

    int i=0;
    string a,b,result;

    while(exp[i]!='\0')
    {
        if(exp[i]>='0' && exp[i]<='9')
        {
            string temp(1,exp[i]);
            top=push(top,temp);
        }
        else
        {
            top=pop(top,&b);
            top=pop(top,&a);

            result="("+a+exp[i]+b+")";

            top=push(top,result);
        }

        i++;
    }

    top=pop(top,&result);

    return result;
}

int main()
{
    string exp;

    cout<<"Enter Postfix Expression : ";
    cin>>exp;

    cout<<"\nInfix Expression : ";
    cout<<postfixToInfix(exp);

    return 0;
}