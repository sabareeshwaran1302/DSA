/*
Representation and Manipulation of Polynomial Using Array

A polynomial can be represented using a single-dimensional array by 
storing the coefficient and exponent alternately.

For example:
P(x)=5x^3 + 4x^2 + 2x +7
Array representation:
[5, 3, 4, 2, 2, 1, 7, 0]
Here:
poly[0] → coefficient of 1st term
poly[1] → exponent of 1st term
poly[2] → coefficient of 2nd term
poly[3] → exponent of 2nd term
...
*/

#include <stdio.h>
#include<stdlib.h>
int main()
{
    int n,i;
    printf("Enter Number of terms : ");
    scanf("%d",&n);
    int *poly= ( int* )malloc( 2 * n * sizeof(int));
    int j=0;
    for(int i=0; i < n * 2 ; i+=2)
    {
        printf("Enter Coefficient of %d th Term : ",j+1);
        scanf("%d",&poly[i]);
        printf("Enter Exponent of %d th Term : ",j+1);
        scanf("%d",&poly[i+1]);
        j++;
    }
    printf("The Polynomial : ");
    for(int i = 0; i < n*2 ;i+=2)
    {
        printf("%dx^%d",poly[i],poly[i+1]);
        if(i< 2*n-2)
            printf("+");
    }
    free(poly);
    return 0;
}

/*
1.Get number of terms n
2.Allocate memory for 2n
3.store coefficient in i and exponents in i+1.

ADDING A TERM TO A POLYNOMIAL
*/
#include <stdio.h>
#include <stdlib.h>

int main()
{
    int n, i, coeff, exp;

    printf("Enter Number of terms : ");
    scanf("%d", &n);

    int *poly = (int *)malloc(2 * n * sizeof(int));
    int j=0;
    for(i = 0; i < 2 * n; i += 2)
    {
        printf("Enter Coefficient of %d th Term : ", j+ 1);
        scanf("%d", &poly[i]);

        printf("Enter Exponent of %d th Term : ", j + 1);
        scanf("%d", &poly[i + 1]);
        j+1;
    }

    printf("Enter coefficient of new term : ");
    scanf("%d", &coeff);

    printf("Enter exponent of new term : ");
    scanf("%d", &exp);

    n++;

    poly = (int *)realloc(poly, 2 * n * sizeof(int)); // USE REALLOC

    poly[2 * n - 2] = coeff; // PREVIOUS TERM TO LAST TERM
    poly[2 * n - 1] = exp; // LAST TERM

    printf("The Polynomial : ");

    for(i = 0; i < 2 * n; i += 2)
    {
        printf("%dx^%d", poly[i], poly[i + 1]);

        if(i < 2 * n - 2) // TO AVOID PRINTING + AFTER LAST TERM
            printf(" + ");
    }

    free(poly);

    return 0;
}
/*
1.REALLOCATE ARRAY SIZE USING REALLOC
2.INCREASE N SIZE


ADDING 2 POLYNOMIALS
Two polynomials can be added by comparing their exponents.

If exponents are equal → add their coefficients.
If the exponent of the first polynomial is greater → copy that term.
If the exponent of the second polynomial is greater → copy that term.
Continue until all terms are processed.
*/
#include <stdio.h>
#include <stdlib.h>

int main()
{
    int n1, n2;

    printf("Enter number of terms in Polynomial 1: ");
    scanf("%d", &n1);

    int *p1 = (int *)malloc(2 * n1 * sizeof(int));

    for(int i = 0; i < 2 * n1; i += 2)
    {
        printf("Enter coefficient and exponent: ");
        scanf("%d %d", &p1[i], &p1[i + 1]);
    }

    printf("Enter number of terms in Polynomial 2: ");
    scanf("%d", &n2);

    int *p2 = (int *)malloc(2 * n2 * sizeof(int));

    for(int i = 0; i < 2 * n2; i += 2)
    {
        printf("Enter coefficient and exponent: ");
        scanf("%d %d", &p2[i], &p2[i + 1]);
    }
    int *p3=(int *)malloc(2*(n1+n2)*sizeof(int));
    int i=0;
    int j=0;
    int k=0;
    while(i < 2*n1 && j<2*n2)
    {
        if(p1[i+1] == p2[j+1])
        {
            p3[k]=p1[i]+p2[j];
            p3[k+1]=p1[i+1];
            i+=2;
            j+=2;
            k+=2;
        }
        else if(p1[i+1] > p2[i+1])
        {
            p3[k]=p1[i];
            p3[k+1]=p1[i+1];
            i+=2;
            k+=2;
        }
        else if(p1[i+1] < p2[i+1])
        {
            p3[k]=p2[j];
            p3[k+1]=p2[j+1];
            j+=2;
            k+=2;
        }
    }
    while(i<2*n1) // FOR COPYING REMAINING TERMS IN P1
    {
        p3[k]=p1[i];
        p3[k+1]=p1[i+1];
        i+=2;
        k+=2;
    }
    while(j<2*n2) // FOR COPYING REMAINING TERMS IN P2
    {
        p3[k]=p2[j];
        p3[k+1]=p2[j+1];
        j+=2;
        k+=2;
    }
    printf("\nResultant Polynomial: ");

    for(i = 0; i < k; i += 2)-
    {
        printf("%dx^%d", p3[i], p3[i + 1]);

        if(i < k - 2)
            printf(" + ");
    }

    free(p1);
    free(p2);
    free(p3);

    return 0;
}

/*
MULTIPLYING 2 POLYNOMIALS
To multiply two polynomials:

1.Take each term of P1 and multiply it with every term of P2.
2. Multiply the coefficients.
3. Add the exponents.
4. If two resulting terms have the same exponent, 
add their coefficients.
*/
#include <stdio.h>
#include <stdlib.h>

int main()
{
    int n1, n2;

    printf("Enter Number of terms in Polynomial 1 : ");
    scanf("%d", &n1);

    int *p1 = (int *)malloc(2 * n1 * sizeof(int));

    for(int i = 0; i < 2 * n1; i += 2)
    {
        printf("Enter Coefficient of %d th Term : ", i / 2 + 1);
        scanf("%d", &p1[i]);

        printf("Enter Exponent of %d th Term : ", i / 2 + 1);
        scanf("%d", &p1[i + 1]);
    }

    printf("\nEnter Number of terms in Polynomial 2 : ");
    scanf("%d", &n2);

    int *p2 = (int *)malloc(2 * n2 * sizeof(int));

    for(int i = 0; i < 2 * n2; i += 2)
    {
        printf("Enter Coefficient of %d th Term : ", i / 2 + 1);
        scanf("%d", &p2[i]);

        printf("Enter Exponent of %d th Term : ", i / 2 + 1);
        scanf("%d", &p2[i + 1]);
    }
    int  k = 0;
    int coeff;
    int exp;
    int *p3 = (int *)malloc(2 * n1 * n2 * sizeof(int));
    for(int i=0;i<2*n1;i+=2)
    {
        for(int j=0;j<2*n2;j+=2)
        {
            coeff=p1[i]*p2[j];
            exp=p1[i+1]+p2[j+1];
            int found=0;
            for(int m=0;m<k;m+=2) // TRAVERSING THE P3 TO 
            {   // CHECK WHETHER THERE IS A TERM WITH SAME EXPONENT
                if(p3[m+1]==exp)
                {
                    found=1;
                    p3[m]+=coeff;
                }
            }
            if(found==0)
            {
                p3[k]=coeff;
                p3[k+1]=exp;
                k+=2;
            }
        }
    }
    printf("\nPolynomial 1 : ");

    for(i = 0; i < 2 * n1; i += 2)
    {
        printf("%dx^%d", p1[i], p1[i + 1]);

        if(i < 2 * n1 - 2)
            printf(" + ");
    }

    printf("\nPolynomial 2 : ");

    for(i = 0; i < 2 * n2; i += 2)
    {
        printf("%dx^%d", p2[i], p2[i + 1]);

        if(i < 2 * n2 - 2)
            printf(" + ");
    }

    printf("\nResultant Polynomial : ");

    for(i = 0; i < k; i += 2)
    {
        printf("%dx^%d", p3[i], p3[i + 1]);

        if(i < k - 2)
            printf(" + ");
    }

    free(p1);
    free(p2);
    free(p3);

    return 0;
}

/*
1. Program to create odd magic square
of size N x N using both loops and recursion.

For an odd magic square, use the Siamese method.

A magic square has numbers 1 to N², where every row, 
column, and both diagonals have the same sum.

For example, N = 3:

8  1  6
3  5  7
4  9  2

The standard algorithm is:

1) Put 1 in the middle column of the first row.
2) For every next number, move one row up and one column 
right.
3) If you go outside the square, wrap around.
4) If the target cell is already occupied, move one row down from the previous position

USING LOOPS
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

void magicSquare(int a[][20],int n)
{
    int row=0;
    int col=n/2; // TO FIND THE MIDDLE COLUMN AS 
// FIRST ELEMENT IS INSERTED IN 1ST ROW MIDDLE COLUMN
    for(int num=1;num<=n*n;num++)
    {
        a[row][col]=num;

        int r=row-1; //new row = current row - 1  → UP
        int c=col+1; //new col = current col + 1  → RIGHT

        // If row goes above the square
        if(r<0)
            r=n-1;

        // If column goes outside right
        if(c>=n)
            c=0;

        // If the new position is already occupied
        if(a[r][c]!=0)
        {
            row=row+1;
        }
        else
        {
            row=r;
            col=c;
        }
    }
}

int main()
{
    int n;
    int a[20][20]={0}; // ALL VALUES ARE INITIALISED TO 0

    cout<<"Enter odd value of N : ";
    cin>>n;

    if(n%2==0)
    {
        cout<<"N must be odd.";
        return 0;
    }

    magicSquare(a,n);

    cout<<"\nMagic Square :\n";
    display(a,n);

    return 0;
} 