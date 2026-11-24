/*

Quick Sort : 

Based on Divide and conquer.
We are choosing a random element as a pivot element and 
move the elements less than pivot to the left of the pivot and
move the elements greater than pivot to the right of the pivot and


Initial : 
pivot | remaining elements
End of Partition : 
less than pivot | pivot | greater than pivot


pivot = first element

start → move right until arr[start] > pivot
end   → move left until arr[end] <= pivot

swap start and end

when start >= end:
    swap pivot with arr[end]

return end


*/


int partition(int arr[], int low, int high)
{ 
// low and high are the indices of  lowerbound and upperbound elements

    int pivot = arr[low]; // choose first element as pivot element

    int start = low;
    int end = high;

    while(start < end)
    {
        while(start < high && arr[start] <= pivot) // move start forward till the arr[start] < pivot
            start++; // Purpose: Skip elements that are already on the correct side of the pivot.

        while(end > low && arr[end] > pivot)
            end--; // Purpose: Skip elements that are already greater than the pivot and correctly belong on the right side

        if(start < end) // if the arr[start] is greater than pivot and arr[end] is less than pivot, swap arr[start] and arr[end]. 
        {
            int temp = arr[start];
            arr[start] = arr[end];
            arr[end] = temp;
        }
    }
// if start > end , then swap arr[low] and arr[end] and return end (index of the pivot element)
// After the pointers meet:
// - Elements before end are less than or equal to the pivot.
// - Elements from end + 1 onward are greater than the pivot.
// - The pivot is still at arr[low].
 // So we swap the pivot with arr[end].
    
    int temp = arr[low];
    arr[low] = arr[end];
    arr[end] = temp;

    return end; // return the index and not the element
}

void quick_sort(int arr[], int low, int high)
{
    if(low < high)
    {
        int p = partition(arr, low, high);

        quick_sort(arr, low, p - 1);
        quick_sort(arr, p + 1, high);
    }
}






//2. Modification – Last element as pivot
//When choosing the last element as pivot, change these lines:

// First element pivot ::
int pivot = arr[low];
int start = low;
int end = high;

//Last element pivot:
int pivot = arr[high];
int start = low;
int end = high - 1;


Why high - 1?
Because the last element itself is the pivot. We should not include it in the scanning process
    
3. Complete partition function – Last element as pivot


int partition(int arr[], int low, int high)
{
    int pivot = arr[high];
    int start = low;
    int end = high - 1;

    while(start <= end)
    {
        while(start <= end && arr[start] <= pivot)
            start++;

        while(start <= end && arr[end] > pivot)
            end--;

        if(start < end)
        {
            int temp = arr[start];
            arr[start] = arr[end];
            arr[end] = temp;
        }
    }

    int temp = arr[start];
    arr[start] = arr[high];
    arr[high] = temp;

    return start;
}

/*

4. Understand the changes
First element as pivot	            Last element as pivot
pivot = arr[low]	                pivot = arr[high]
start = low	                        start = low
end = high	                        end = high-1
Final swap: arr[low] with arr[end]	Final swap: arr[start] with arr[high]
Return end	                        Return start

Remember the scanning conditions:
while(start <= end && arr[start] <= pivot)
    start++;

Moves start until it finds an element greater than pivot.
while(start <= end && arr[end] > pivot)
    end--;

*/
// Call using : 
quick_sort(arr, 0, n - 1);
