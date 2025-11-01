// == Container With Most Water ==
// Checking all possible boundaries - O(n^2) Time and O(1) Space
// Using Two Pointers - O(n) Time and O(1) Space

#include <iostream>
#include <vector>
#include <algorithm>

using std::cout;
using std::endl;
using std::vector;
using vi = vector<int>;
using std::min;
using std::max;

// Checking all possible boundaries
int maxWater(vi& arr)
{
    int n = arr.size();
    int res = 0;
    for (int i = 0; i < n; i++)
    {
        for (int j = i + 1; j < n; j++)
        {
            int amount = min(arr[i], arr[j])*(j-i);
            res = max(amount, res);
        }
    }
    return res;
}

// using Two pointers
int maxWater2(vi& arr)
{
    int left = 0, right = arr.size() - 1;
    int res = 0;

    while (left < right)
    {
        int water = min(arr[left], arr[right]) * (right - left);
        res = max(res, water);

        if (arr[left] < arr[right])
            left += 1;
        else
            right -= 1;
    }
    return res;
}

int main() 
{
    vi arr = {2, 1, 8, 6, 4, 6, 5, 5};

    cout << "Naive approach: " << maxWater(arr) << endl;
    cout << "Two-pointers approach: " << maxWater2(arr) << endl;
}