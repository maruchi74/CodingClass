// -- Search in Rotated Sorted Array --
// Using linear search : O(N), O(1)
// Using Binary Search Twice : O(logN), O(1)
// Using Single Binary Search : O(logN), O(1)

#include <iostream>
#include <vector>
#include <stdio.h>


using std::cout;
using std::endl;
using std::vector;

// using linear search
int linearSearch (const vector<int>& arr, int key)
{
    for (int i = 0; i < arr.size(); i++)
    {
        if (arr[i] == key) return i;
    }
    return -1;
}

// using binary search twice
int binarySearch_0(const vector<int>& arr, int lo, int hi, int key)
{
    while (lo <= hi)
    {
        int mid = lo + (hi - lo) / 2;
        if (arr[mid] == key) return mid;
        if (arr[mid] < key) lo = mid+1;
        else hi = mid - 1;
    }
    return -1;
}
int findPivot(const vector<int>& arr, int lo, int hi)
{
    while (lo < hi)
    {
        if (arr[lo] <= arr[hi]) return lo;

        int mid = (lo + hi) / 2;

        if (arr[mid] > arr[hi]) 
            lo  = mid + 1;
        else 
            hi = mid;
    }
    return lo;
}
int search(const vector<int>& arr, int key)
{
    int n = arr.size();
    int pivot = findPivot(arr, 0, n-1);

    if (arr[pivot] == key) return pivot;

    if (pivot == 0)
        return binarySearch_0(arr, 0, n-1, key);
        
    if (arr[0] <= key)
        return binarySearch_0(arr, 0, pivot-1, key);
    
    return binarySearch_0(arr, pivot+1, n-1, key);
}

// using single binary search 
int binarySearch_single(vector<int>& arr, int key)
{
    int lo = 0, hi = arr.size() - 1;

    while (lo <= hi)
    {
        int mid = lo + (hi - lo) / 2;

        if (arr[mid] == key) return mid;

        // If Left half is sorted
        if (arr[mid] >= arr[lo]) 
        {
            if (key >= arr[lo] && key < arr[mid])
                hi = mid - 1;
            else 
                lo = mid + 1;
        }
        // If Right half is sorted
        else 
        {
            if (key > arr[mid] && key <= arr[hi])
                lo = mid + 1;
            else
                hi = mid - 1;
        }
        
    }    
    return -1;  
}



int main() 
{
    vector<int> arr = {5, 6, 7, 8, 9, 10, 1, 2, 3};
    int key = 3;

    printf("%d\n", linearSearch(arr, key));

    printf("%d\n", search(arr, key));

    printf("%d\n", binarySearch_single(arr, key));

    return 0;
}