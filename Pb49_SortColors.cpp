// ==  Sort Colors without std::sort ==
// [Better Approach] Counting 0s, 1s and 2s - Two Pass
// Dutch National Flag Algorithm - One Pass - O(n) Time and O(1) Space

#include <iostream>
#include <vector>
#include <algorithm>

using std::cout;
using std::endl;
using std::vector;
using std::swap;

void sort012(vector<int>& arr)
{
    int n = arr.size();
    int c0 = 0, c1 = 0, c2 = 0;

    for (int i = 0; i < n; i++)
    {
        if (arr[i] == 0) c0 += 1;
        else if (arr[i] == 1) c1 += 1;
        else c2 += 1;
    }

    int idx = 0;

    for (int i = 0; i < c0; i++) 
        arr[idx++] = 0;
    
    for (int i = 0; i < c1; i++)
        arr[idx++] = 1;
    
    for (int i = 0; i < c2; i++)
        arr[idx++] = 2;
}

// using Dutch National Flag Algorithm : one-pass algorithm
void sort_dnf(vector<int>& arr)
{
    int n = arr.size();
    int lo = 0, mid = 0, hi = n-1;

    while (mid <= hi)
    {
        if (arr[mid] == 0)
            // swap(arr[lo++], arr[mid++]);
            swap(arr[mid++], arr[lo++]);
        else if (arr[mid] == 1)
            mid++;
        else 
            swap(arr[mid], arr[hi--]);
    }
}

/*
void sortColors(vector<int>& nums) 
{
    int idx0 = 0;
    int idx2 = nums.size() - 1;
    int i = 0;

    while (i <= idx2) {
        if (nums[i] == 0) {
            swap(nums[i], nums[idx0]);
            idx0++;
            i++;
        }
        else if (nums[i] == 2) {
            swap(nums[i], nums[idx2]);
            idx2--;  
        }
        else {
            i++;
        }      
    }
}
*/

int main() 
{
    vector<int> arr = {0, 1, 2, 0, 1, 2};
    
    // sort012(arr);
    sort_dnf(arr);

    for (int i = 0; i < arr.size(); i++)
        cout << arr[i] << " ";

    cout << endl;

    return 0;
}

