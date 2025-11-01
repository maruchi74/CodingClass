// -- Binary Search Algorithm at the sorted array : LogN --

#include <iostream>
#include <vector>

using std::cout;
using std::endl;
using std::vector;

int binarySearch_iterative(const vector<int>& arr, int target)
{
    int low = 0;
    int high = arr.size() - 1;

    while (low <= high)
    {
        int mid = low + (high-low)/2;
        if (arr[mid] == target) return mid;
        if (arr[mid] < target) 
            low = mid + 1;
        else 
            high = mid - 1;
    }

    return -1;
}

int binarySearch_rec(const vector<int>& arr, int low, int high, int target)
{
    if (low <= high)
    {
        int mid = low + (high - low) / 2;

        if (arr[mid] == target) return mid;
        if (arr[mid] > target) 
            return binarySearch_rec(arr, low, mid-1, target);
        else return binarySearch_rec(arr, mid+1, high, target);
    }
    
    return -1;
}


int main()
{
    vector<int> arr = {2, 3, 4, 10, 37, 50};
    int target = 37;

    int low = 0;
    int high = arr.size() - 1;

    int result = binarySearch_iterative(arr, target);
    // int result = binarySearch_rec(arr, low, high, target);

    if (result == -1) cout << "Element is not present: " << result << endl;
    else cout << "Element is present at: " << result << endl;

    return 0;
}