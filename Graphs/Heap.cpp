// Min Heap – Complete Code
#include <iostream>
using namespace std;

#define MAX 100

// Swap two elements
void swap(int &a, int &b)
{
    int temp = a;
    a = b;
    b = temp;
}

// Heapify upwards (used in insertion)
void heapifyUp(int heap[], int i)
{
    while(i > 0)
    {
        int parent = (i - 1) / 2;

        if(heap[i] < heap[parent])
        {
            swap(heap[i], heap[parent]);
            i = parent;
        }
        else
            break;
    }
}

// Heapify downwards (used in deletion/building)
void heapifyDown(int heap[], int n, int i)
{
    int smallest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if(left < n && heap[left] < heap[smallest])
        smallest = left;

    if(right < n && heap[right] < heap[smallest])
        smallest = right;

    if(smallest != i)
    {
        swap(heap[i], heap[smallest]);
        heapifyDown(heap, n, smallest);
    }
}

// Insert an element
void insert(int heap[], int &n, int value)
{
    if(n == MAX)
        return;

    heap[n] = value;
    n++;

    heapifyUp(heap, n - 1);
}

// Delete minimum element (root)
int deleteMin(int heap[], int &n)
{
    if(n == 0)
        return -1;

    int minValue = heap[0];

    heap[0] = heap[n - 1];
    n--;

    if(n > 0)
        heapifyDown(heap, n, 0);

    return minValue;
}

// Get minimum element
int getMin(int heap[], int n)
{
    if(n == 0)
        return -1;

    return heap[0];
}

// Build Min Heap from an array
void buildMinHeap(int heap[], int n)
{
    for(int i = n / 2 - 1; i >= 0; i--)
    {
        heapifyDown(heap, n, i);
    }
}

// Display heap
void display(int heap[], int n)
{
    for(int i = 0; i < n; i++)
        cout << heap[i] << " ";

    cout << endl;
}

int main()
{
    int heap[MAX] = {40, 20, 30, 10, 50};
    int n = 5;

    buildMinHeap(heap, n);
    display(heap, n);

    insert(heap, n, 5);
    display(heap, n);

    cout << "Minimum: " << getMin(heap, n) << endl;

    cout << "Deleted: " << deleteMin(heap, n) << endl;
    display(heap, n);

    return 0;
}



// Max Heap : 

#include <iostream>
using namespace std;

#define MAX 100

// Swap two elements
void swap(int &a, int &b)
{
    int temp = a;
    a = b;
    b = temp;
}

// Heapify upwards
void heapifyUp(int heap[], int i)
{
    while(i > 0)
    {
        int parent = (i - 1) / 2;

        if(heap[i] > heap[parent])
        {
            swap(heap[i], heap[parent]);
            i = parent;
        }
        else
            break;
    }
}

// Heapify downwards
void heapifyDown(int heap[], int n, int i)
{
    int largest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if(left < n && heap[left] > heap[largest])
        largest = left;

    if(right < n && heap[right] > heap[largest])
        largest = right;

    if(largest != i)
    {
        swap(heap[i], heap[largest]);
        heapifyDown(heap, n, largest);
    }
}

// Insert an element
void insert(int heap[], int &n, int value)
{
    if(n == MAX)
        return;

    heap[n] = value;
    n++;

    heapifyUp(heap, n - 1);
}

// Delete maximum element (root)
int deleteMax(int heap[], int &n)
{
    if(n == 0)
        return -1;

    int maxValue = heap[0];

    heap[0] = heap[n - 1];
    n--;

    if(n > 0)
        heapifyDown(heap, n, 0);

    return maxValue;
}

// Get maximum element
int getMax(int heap[], int n)
{
    if(n == 0)
        return -1;

    return heap[0];
}

// Build Max Heap
void buildMaxHeap(int heap[], int n)
{
    for(int i = n / 2 - 1; i >= 0; i--)
    {
        heapifyDown(heap, n, i);
    }
}

// Display heap
void display(int heap[], int n)
{
    for(int i = 0; i < n; i++)
        cout << heap[i] << " ";

    cout << endl;
}

int main()
{
    int heap[MAX] = {40, 20, 30, 10, 50};
    int n = 5;

    buildMaxHeap(heap, n);
    display(heap, n);

    insert(heap, n, 60);
    display(heap, n);

    cout << "Maximum: " << getMax(heap, n) << endl;

    cout << "Deleted: " << deleteMax(heap, n) << endl;
    display(heap, n);

    return 0;
}

