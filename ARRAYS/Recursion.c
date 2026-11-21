/*
MAGIC SQUARE USING RECURSION
*/
#include <iostream>
using namespace std;

void display(int a[][20],int n)
{
    for(int i=0;i<n;i++)
    {
        for(int j=0;j<n;j++)
        {
            cout<<a[i][j]<<"\t";
        }
        cout<<endl;
    }
}

void magicSquare(int a[][20],int n,int num,int row,int col)
{
    // All numbers are placed
    if(num>n*n)
        return;

    // Place current number
    a[row][col]=num;

    // Move UP and RIGHT
    int r=row-1;
    int c=col+1;

    // If row goes above the square
    if(r<0)
        r=n-1;

    // If column goes outside right
    if(c>=n)
        c=0;

    // If position is already occupied
    if(a[r][c]!=0)
    {
        row=row+1;
    }
    else // else is only for previous if ie.only to 
//check position already occupied or not.
    {
        row=r;
        col=c;
    }

    // Place next number
    magicSquare(a,n,num+1,row,col);
}

int main()
{
    int n;
    int a[20][20]={0};

    cout<<"Enter odd value of N : ";
    cin>>n;

    if(n%2==0)
    {
        cout<<"N must be odd.";
        return 0;
    }

    int row=0;
    int col=n/2;

    magicSquare(a,n,1,row,col);

    cout<<"\nMagic Square :\n";
    display(a,n);

    return 0;
}
/*
. Program to generate all 
possible permutations of a 
given set of symbols using recursion.
*/
#include <iostream>
#include <string>
using namespace std;

void swap(char &a,char &b)
{
    char temp=a;
    a=b;
    b=temp;
}

void permutation(string &s,int start,int end)
{
    if(start==end)
    {
        cout<<s<<endl;
        return;
    }

    for(int i=start;i<=end;i++)
    {
        swap(s[start],s[i]);

        permutation(s,start+1,end);

        swap(s[start],s[i]);
    }
}

int main()
{
    string s;

    cout<<"Enter the set of symbols : ";
    cin>>s;

    cout<<"\nAll Possible Permutations :\n";

    permutation(s,0,s.length()-1);

    return 0;
}

/*
3.	Program to generate the power
set of the given set of values.
Include it OR don't include it.

For a set {A, B, C}, the power set is:

{}
{A}
{B}
{C}
{A,B}
{A,C}
{B,C}
{A,B,C}
*/
#include <iostream>
#include <string>
using namespace std;

void powerSet(string s,string current,int index)
{
    if(index==s.length())
    {
        cout<<"{ "<<current<<" }"<<endl;
        return;
    }

    // Do not include current element
    powerSet(s,current,index+1);

    // Include current element
    powerSet(s,current+s[index],index+1);
}

int main()
{
    string s;

    cout<<"Enter the set of values : ";
    cin>>s;

    cout<<"\nPower Set :\n";

    powerSet(s,"",0);

    return 0;
}

/*
4.	Tower of Hanoi.

Basic idea

We have 3 rods:

Source       Auxiliary       Destination
   A             B                C

To move n disks from A → C:

Move n-1 disks from A → B
Move the largest disk from A → C
Move n-1 disks from B → C
*/
#include <iostream>
using namespace std;

void towerOfHanoi(int n,char source,char auxiliary,char destination)
{
    if(n==1)
    {
        cout<<"Move disk 1 from "<<source<<" to "<<destination<<endl;
        return;
    }

    towerOfHanoi(n-1,source,destination,auxiliary);

    cout<<"Move disk "<<n<<" from "<<source<<" to "<<destination<<endl;

    towerOfHanoi(n-1,auxiliary,source,destination);
}

int main()
{
    int n;

    cout<<"Enter number of disks : ";
    cin>>n;

    cout<<"\nSteps :\n";

    towerOfHanoi(n,'A','B','C');

    return 0;
}
/*
Program to find the shortest 
path from a maze.

For your recursion portion, 
this is usually solved using 
backtracking.

We have a maze where:

1 → path
0 → blocked

Example:

1 0 0 0
1 1 0 1
0 1 0 0
1 1 1 1

We start at (0,0) and want to reach (n-1,n-1).

At every cell, try:

Down
Right
Up
Left

If a path doesn't work, 
go back and try another direction.
*/
#include <iostream>
using namespace std;

#define MAX 20

int maze[MAX][MAX];
int visited[MAX][MAX];

int n;

bool isSafe(int row,int col)
{
    if(row<0 || row>=n || col<0 || col>=n)
        return false;

    if(maze[row][col]==0)
        return false;

    if(visited[row][col]==1)
        return false;

    return true;
}

bool findPath(int row,int col)
{
    if(row==n-1 && col==n-1)
    {
        visited[row][col]=1;
        return true;
    }

    if(!isSafe(row,col))
        return false;

    visited[row][col]=1;

    // Down
    if(findPath(row+1,col))
        return true;

    // Right
    if(findPath(row,col+1))
        return true;

    // Up
    if(findPath(row-1,col))
        return true;

    // Left
    if(findPath(row,col-1))
        return true;

    visited[row][col]=0;

    return false;
}

void displayPath()
{
    for(int i=0;i<n;i++)
    {
        for(int j=0;j<n;j++)
        {
            cout<<visited[i][j]<<" ";
        }

        cout<<endl;
    }
}

int main()
{
    cout<<"Enter size of maze : ";
    cin>>n;

    cout<<"Enter maze :\n";

    for(int i=0;i<n;i++)
    {
        for(int j=0;j<n;j++)
        {
            cin>>maze[i][j];
            visited[i][j]=0;
        }
    }

    if(findPath(0,0))
    {
        cout<<"\nPath :\n";
        displayPath();
    }
    else
    {
        cout<<"\nNo Path Exists.";
    }

    return 0;
}

/*
Program to add two sparse 
matrices.

What is a Sparse Matrix?

A sparse matrix is a matrix in which most of the elements are 0 and only a few elements are non-zero.

Example:

0  0  5  0
0  0  0  0
3  0  0  7
0  0  0  0

Here, there are 16 elements, but only 3 non-zero elements.

Instead of storing all 16 elements, we store only the non-zero elements along with their row, column, and value.

Row   Col   Value
 0     2      5
 2     0      3
 2     3      7

So each non-zero element is represented as:

(row, column, value)
Adding two sparse matrices

When adding them:

If row and column are the same, add their values.
If positions are different, copy the element having the smaller position.
Finally, copy any remaining elements.
*/
#include <iostream>
using namespace std;

#define MAX 100

typedef struct
{
    int row;
    int col;
    int value;
}TERM;

void display(TERM a[],int n)
{
    cout<<"Row\tCol\tValue\n";

    for(int i=0;i<n;i++)
    {
        cout<<a[i].row<<"\t"
            <<a[i].col<<"\t"
            <<a[i].value<<endl;
    }
}

int addSparse(TERM a[],int n1,TERM b[],int n2,TERM c[])
{
    int i=0,j=0,k=0;

    while(i<n1 && j<n2)
    {
        if(a[i].row==b[j].row &&
           a[i].col==b[j].col)
        {
            int sum=a[i].value+b[j].value;

            if(sum!=0)
            {
                c[k].row=a[i].row;
                c[k].col=a[i].col;
                c[k].value=sum;
                k++;
            }

            i++;
            j++;
        }
        else if(a[i].row<b[j].row ||
               (a[i].row==b[j].row &&
                a[i].col<b[j].col))
        {
            c[k]=a[i];
            k++;
            i++;
        }
        else
        {
            c[k]=b[j];
            k++;
            j++;
        }
    }

    while(i<n1)
    {
        c[k]=a[i];
        k++;
        i++;
    }

    while(j<n2)
    {
        c[k]=b[j];
        k++;
        j++;
    }

    return k;
}

int main()
{
    TERM a[MAX],b[MAX],c[MAX];
    int n1,n2,n3;

    cout<<"Enter Number of Non-Zero Elements in Matrix A : ";
    cin>>n1;

    cout<<"Enter Row Column Value :\n";

    for(int i=0;i<n1;i++)
        cin>>a[i].row>>a[i].col>>a[i].value;

    cout<<"\nEnter Number of Non-Zero Elements in Matrix B : ";
    cin>>n2;

    cout<<"Enter Row Column Value :\n";

    for(int i=0;i<n2;i++)
        cin>>b[i].row>>b[i].col>>b[i].value;

    n3=addSparse(a,n1,b,n2,c);

    cout<<"\nResult :\n";
    display(c,n3);

    return 0;
}