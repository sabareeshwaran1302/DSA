/*
BINARY SEARCH TREE IMPLEMENTATIONS

*/
#include <iostream>
using namespace std;

typedef struct node
{
    int data;
    struct node *left;
    struct node *right;
} BT;

BT *makeNode(int data)
{
    BT *t=new BT;

    t->data=data;
    t->left=NULL;
    t->right=NULL;

    return t;
}

void inOrder(BT *t)
{
    if(t)
    {
        inOrder(t->left);
        cout<<t->data<<" ";
        inOrder(t->right);
    }
}

void preOrder(BT *t)
{
    if(t)
    {
        cout<<t->data<<" ";
        preOrder(t->left);
        preOrder(t->right);
    }
}

void postOrder(BT *t)
{
    if(t)
    {
        postOrder(t->left);
        postOrder(t->right);
        cout<<t->data<<" ";
    }
}

BT *insert(BT *t,int data)
{
    if(!t)
        return makeNode(data);

    if(t->data>data)
        t->left=insert(t->left,data);

    else if(t->data<data)
        t->right=insert(t->right,data);

    return t;
}

int search(BT *t,int data)
{
    if(!t)
        return 0;

    if(t->data==data)
        return 1;

    if(t->data>data)
        return search(t->left,data);

    return search(t->right,data);
}

int count(BT *t)
{
    if(!t)
        return 0;

    return 1+count(t->left)+count(t->right);
}

int countLeaf(BT *t)
{
    if(!t)
        return 0;

    if(!t->left && !t->right)
        return 1;

    return countLeaf(t->left)+countLeaf(t->right);
}

int height(BT *t)
{
    if(!t)
        return 0;

    int l=height(t->left);
    int r=height(t->right);

    if(l>r)
        return l+1;

    return r+1;
}

int minimum(BT *t)
{
    if(!t)
        return -9999;

    while(t->left)
        t=t->left;

    return t->data;
}

int maximum(BT *t)
{
    if(!t)
        return -9999;

    while(t->right)
        t=t->right;

    return t->data;
}

BT *findMin(BT *t)
{
    while(t->left)
        t=t->left;

    return t;
}

BT *deleteNode(BT *t,int data)
{
    if(!t)
        return NULL;

    if(data<t->data)
    {
        t->left=deleteNode(t->left,data);
    }
    else if(data>t->data)
    {
        t->right=deleteNode(t->right,data);
    }
    else
    {
        /* No child */
        if(!t->left && !t->right)
        {
            delete t;
            return NULL;
        }

        /* Only right child */
        if(!t->left)
        {
            BT *temp=t->right;
            delete t;
            return temp;
        }

        /* Only left child */
        if(!t->right)
        {
            BT *temp=t->left;
            delete t;
            return temp;
        }

        /* Two children */
        BT *temp=findMin(t->right);

        t->data=temp->data;

        t->right=deleteNode(t->right,temp->data);
    }

    return t;
}

int main()
{
    BT *t=NULL;
    int n,data;

    cout<<"Enter Number of Elements : ";
    cin>>n;

    for(int i=0;i<n;i++)
    {
        cout<<"Enter "<<i+1<<" Element : ";
        cin>>data;

        t=insert(t,data);
    }

    cout<<"\nInorder : ";
    inOrder(t);

    cout<<"\nPreorder : ";
    preOrder(t);

    cout<<"\nPostorder : ";
    postOrder(t);

    cout<<"\n\nNumber of Nodes : "<<count(t);

    cout<<"\nNumber of Leaf Nodes : "<<countLeaf(t);

    cout<<"\nHeight : "<<height(t);

    cout<<"\nMinimum : "<<minimum(t);

    cout<<"\nMaximum : "<<maximum(t);

    cout<<"\n\nEnter Element to Search : ";
    cin>>data;

    if(search(t,data))
        cout<<"Element Found";
    else
        cout<<"Element Not Found";

    cout<<"\n\nEnter Element to Delete : ";
    cin>>data;

    if(search(t,data))
    {
        t=deleteNode(t,data);

        cout<<"Inorder after Deletion : ";
        inOrder(t);
    }
    else
    {
        cout<<"Element Not Found";
    }

    return 0;
}

/*
1.	Create a BST by inserting n 
no. of strings and count
i)	No. of leaf nodes
ii)	No of nodes with 1 child
iii)No of nodes with 2 children
Display the BST content with inorder 
traversal.

*/
#include <iostream>
#include <string>
using namespace std;

typedef struct node
{
    string data;
    struct node *left, *right;
} BT;

BT* makeNode(string data)
{
    BT *t = new BT;

    t->data = data;
    t->left = NULL;
    t->right = NULL;

    return t;
}

void inOrder(BT *t)
{
    if(t)
    {
        inOrder(t->left);
        cout << t->data << " ";
        inOrder(t->right);
    }
}

BT* insert(BT *t, string data)
{
    if(!t)
        return makeNode(data);

    if(t->data > data)
        t->left = insert(t->left, data);

    else if(t->data < data)
        t->right = insert(t->right, data);

    return t;
}

void countnodes(BT *t, int *nochild, int *onechild, int *twochild)
{
    if(!t)
        return;

    if(!t->left && !t->right)
    {
        (*nochild)++;
    }
    else if(!t->left || !t->right)
    {
        (*onechild)++;
    }
    else
    {
        (*twochild)++;
    }

    countnodes(t->left, nochild, onechild, twochild);
    countnodes(t->right, nochild, onechild, twochild);
}

int main()
{
    BT *t = NULL;
    int n;
    string data;

    cout << "Enter number of strings: ";
    cin >> n;

    for(int i = 0; i < n; i++)
    {
        cout << "Enter string: ";
        cin >> data;

        t = insert(t, data);
    }

    cout << "\nInorder traversal: ";
    inOrder(t);

    int nochild = 0;
    int onechild = 0;
    int twochild = 0;

    countnodes(t, &nochild, &onechild, &twochild);

    cout << "\n\nNo Child Nodes : " << nochild;
    cout << "\nOne Child Nodes : " << onechild;
    cout << "\nTwo Child Nodes : " << twochild;

    return 0;
}
/*
2.	Create a BST by inserting 500 
random integers within the range 0-9.
Every duplicate value should be 
counted in the respective nodes.
Print frequency of occurrences of
all the values.
*/
#include <stdio.h>
#include <malloc.h>
#include <stdlib.h>

typedef struct node
{
    int data;
    int freq;
    struct node *left, *right;
} BT;

BT* makeNode(int data)
{
    BT *t = (BT *)malloc(sizeof(BT));

    t->data = data;
    t->freq = 1;
    t->left = NULL;
    t->right = NULL;

    return t;
}

void inOrder(BT *t)
{
    if(t)
    {
        inOrder(t->left);

        printf("%5d %5d\n", t->data, t->freq);

        inOrder(t->right);
    }
}

BT* insert(BT *t, int data)
{
    if(!t)
        return makeNode(data);

    if(t->data == data)
    {
        t->freq++;
    }
    else if(t->data > data)
    {
        t->left = insert(t->left, data);
    }
    else
    {
        t->right = insert(t->right, data);
    }

    return t;
}

int main()
{
    BT *t = NULL;

    for(int i = 0; i < 500; i++)
    {
        t = insert(t, rand() % 10);
    }

    printf("Value    Frequency\n");
    inOrder(t);

    return 0;
}

/*
3.	Validate the following character
sequence DaUaKa where 
D is the declaration of a,
U is the use of a and 
K is the killing or deletion of a.
*/
#include <stdio.h>
#include <malloc.h>
#include <stdlib.h>

typedef struct node
{
    char data;
    struct node *left, *right;
} BT;

BT* makeNode(char data)
{
    BT *t = (BT *)malloc(sizeof(BT));

    t->data = data;
    t->left = NULL;
    t->right = NULL;

    return t;
}

void inOrder(BT *t)
{
    if(t)
    {
        inOrder(t->left);
        printf("%5c", t->data);
        inOrder(t->right);
    }
}

char find_min(BT *t)
{
    if(t->left == NULL)
        return t->data;

    return find_min(t->left);
}

BT* insert(BT *t, char data)
{
    if(!t)
        return makeNode(data);

    if(t->data > data)
        t->left = insert(t->left, data);

    else if(t->data < data)
        t->right = insert(t->right, data);

    return t;
}

int search(BT *t, char data)
{
    if(!t)
        return 0;

    if(t->data == data)
        return 1;

    if(t->data > data)
        return search(t->left, data);

    return search(t->right, data);
}

BT* del(BT *t, char data)
{
    if(!t)
        return NULL;

    if(t->data > data)
    {
        t->left = del(t->left, data);
    }
    else if(t->data < data)
    {
        t->right = del(t->right, data);
    }
    else
    {
        if(!t->left && !t->right)
        {
            free(t);
            return NULL;
        }

        if(!t->left)
        {
            BT *temp = t->right;
            free(t);
            return temp;
        }

        if(!t->right)
        {
            BT *temp = t->left;
            free(t);
            return temp;
        }

        t->data = find_min(t->right);
        t->right = del(t->right, t->data);
    }

    return t;
}

int validate(char s[])
{
    BT *t = NULL;
    int i = 0;

    while(s[i] != '\0')
    {
        if(s[i] != 'D' && s[i] != 'U' && s[i] != 'K')
            return 0;

        char data = s[i + 1];

        if(data == '\0')
            return 0;

        if(s[i] == 'D')
        {
            if(search(t, data))
                return 0;

            t = insert(t, data);
        }

        else if(s[i] == 'U')
        {
            if(!search(t, data))
                return 0;
        }

        else if(s[i] == 'K')
        {
            if(!search(t, data))
                return 0;

            t = del(t, data);
        }

        i += 2;
    }

    return 1;
}

int main()
{
    char s[100];

    printf("Enter Character Sequence : ");
    scanf("%s", s);

    if(validate(s))
        printf("\nValid Sequence.\n");
    else
        printf("\nInvalid Sequence.\n");

    return 0;
}