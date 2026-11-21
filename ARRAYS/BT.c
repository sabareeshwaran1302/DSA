/*
BINARY TREE IMPLEMENTATIONS

*/
#include <stdio.h>
#include <malloc.h>

typedef struct btree
{
    int data;
    struct btree *left;
    struct btree *right;
} BTREE;


/* Create a new node */
BTREE *makeNode(int data)
{
    BTREE *t=(BTREE *)malloc(sizeof(BTREE));

    t->data=data;
    t->left=NULL;
    t->right=NULL;

    return t;
}


/* Create Binary Tree using Depth order */
BTREE *createByDepth()
{
    int data;

    scanf("%d",&data);

    if(data)
    {
        BTREE *newNode=makeNode(data);

        printf("Left of %d <int> ... ",newNode->data);
        newNode->left=createByDepth();

        printf("Right of %d <int> ... ",newNode->data);
        newNode->right=createByDepth();

        return newNode;
    }

    return NULL;
}


/* Create Binary Tree using Level order */
BTREE *createByLevel()
{
    BTREE *root,*current,*Q[50];

    int r=0,f=0,data;

    printf("Root node value <int> ... ");
    scanf("%d",&data);

    if(!data)
        return NULL;

    root=makeNode(data);

    Q[++r]=root;

    while(f!=r)
    {
        current=Q[++f];

        printf("Left of %d <int> ... ",current->data);
        scanf("%d",&data);

        if(data)
        {
            current->left=makeNode(data);
            Q[++r]=current->left;
        }

        printf("Right of %d <int> ... ",current->data);
        scanf("%d",&data);

        if(data)
        {
            current->right=makeNode(data);
            Q[++r]=current->right;
        }
    }

    return root;
}


/* Preorder : Root Left Right */
void preorder(BTREE *t)
{
    if(t==NULL)
        return;

    printf("%5d",t->data);

    preorder(t->left);
    preorder(t->right);
}


/* Inorder : Left Root Right */
void inorder(BTREE *t)
{
    if(t==NULL)
        return;

    inorder(t->left);

    printf("%5d",t->data);

    inorder(t->right);
}


/* Postorder : Left Right Root */
void postorder(BTREE *t)
{
    if(t==NULL)
        return;

    postorder(t->left);
    postorder(t->right);

    printf("%5d",t->data);
}


/* Level Order Traversal */
void levelorder(BTREE *t)
{
    BTREE *current,*Q[50];

    int r=0,f=0;

    if(t)
        Q[++r]=t;

    while(f!=r)
    {
        current=Q[++f];

        printf("%5d",current->data);

        if(current->left)
            Q[++r]=current->left;

        if(current->right)
            Q[++r]=current->right;
    }
}


/* Search an element */
int search(BTREE *t,int data)
{
    if(t==NULL)
        return 0;

    if(t->data==data)
        return 1;

    if(search(t->left,data))
        return 1;

    return search(t->right,data);
}


/* Count total number of nodes */
int countNodes(BTREE *t)
{
    if(t==NULL)
        return 0;

    return 1+countNodes(t->left)+countNodes(t->right);
}


/* Count leaf nodes */
int countLeaf(BTREE *t)
{
    if(t==NULL)
        return 0;

    if(t->left==NULL && t->right==NULL)
        return 1;

    return countLeaf(t->left)+countLeaf(t->right);
}


/* Count non-leaf nodes */
int countNonLeaf(BTREE *t)
{
    if(t==NULL)
        return 0;

    if(t->left==NULL && t->right==NULL)
        return 0;

    return 1+countNonLeaf(t->left)+countNonLeaf(t->right);
}


/* Find height of Binary Tree */
int height(BTREE *t)
{
    if(t==NULL)
        return 0;

    int leftHeight=height(t->left);
    int rightHeight=height(t->right);

    if(leftHeight>rightHeight)
        return 1+leftHeight;

    return 1+rightHeight;
}


/* Find sum of all nodes */
int sumNodes(BTREE *t)
{
    if(t==NULL)
        return 0;

    return t->data+
           sumNodes(t->left)+
           sumNodes(t->right);
}


/* Find maximum value */
int maximum(BTREE *t)
{
    if(t==NULL)
        return -9999;

    int max=t->data;

    int left=maximum(t->left);
    int right=maximum(t->right);

    if(left>max)
        max=left;

    if(right>max)
        max=right;

    return max;
}


/* Find minimum value */
int minimum(BTREE *t)
{
    if(t==NULL)
        return 9999;

    int min=t->data;

    int left=minimum(t->left);
    int right=minimum(t->right);

    if(left<min)
        min=left;

    if(right<min)
        min=right;

    return min;
}


/* Create Mirror of Binary Tree */
BTREE *mirror(BTREE *t)
{
    if(t==NULL)
        return NULL;

    BTREE *temp=t->left;

    t->left=t->right;
    t->right=temp;

    mirror(t->left);
    mirror(t->right);

    return t;
}


/* Free/Delete entire Binary Tree */
void deleteTree(BTREE *t)
{
    if(t==NULL)
        return;

    deleteTree(t->left);
    deleteTree(t->right);

    free(t);
}


int main()
{
    BTREE *t=NULL;
    int data;

    printf("Enter Root value and tree in depth order:\n");
    t=createByDepth();

    printf("\nPreorder : ");
    preorder(t);

    printf("\nInorder : ");
    inorder(t);

    printf("\nPostorder : ");
    postorder(t);

    printf("\nLevel Order : ");
    levelorder(t);

    printf("\n\nEnter Element to Search : ");
    scanf("%d",&data);

    if(search(t,data))
        printf("Element Found");
    else
        printf("Element Not Found");

    printf("\n\nNumber of Nodes : %d",countNodes(t));

    printf("\nNumber of Leaf Nodes : %d",countLeaf(t));

    printf("\nNumber of Non-Leaf Nodes : %d",countNonLeaf(t));

    printf("\nHeight of Tree : %d",height(t));

    printf("\nSum of Nodes : %d",sumNodes(t));

    printf("\nMaximum Value : %d",maximum(t));

    printf("\nMinimum Value : %d",minimum(t));

    printf("\n\nMirror Tree : ");
    mirror(t);
    levelorder(t);

    deleteTree(t);

    return 0;
}