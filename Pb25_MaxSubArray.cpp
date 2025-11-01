// -- Maximum Subarray

#include <iostream>
#include <vector>
#include <algorithm>

using std::cout;
using std::endl;
using std::vector;
using std::max;

// Nested loop O(N^2)
int maxSubarraySum(vector<int>& arr)
{
    int res = arr[0];

    for (int i = 0; i < arr.size(); i++)
    {
        int currSum = 0;

        for (int j = i; j < arr.size(); j++)
        {
            currSum += arr[j];
            res = max(res, currSum); 
        }
    }
    return res;
}

// Kadanes' Algorithm O(N)
int maxSubarraySum_Kadane(vector<int>& arr)
{
    int res = arr[0];
    int maxEnding = arr[0];
 
    for (int i = 1; i < arr.size(); i++)
    {
        maxEnding = max(arr[i], maxEnding + arr[i]);
        res = max(res, maxEnding);
    }
    return res;
}

int main() {
    vector<int> arr = {2, 3, -8, 7, -1, 2, 3};

    cout << maxSubarraySum(arr) << endl;
    cout << maxSubarraySum_Kadane(arr) << endl;

    return 0;
}