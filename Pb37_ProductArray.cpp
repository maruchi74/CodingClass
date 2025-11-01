// === Product of Array Except Self ==
// Nested Loop : O(N^2), O(1)
// Using Prefix and Suffix Array : O(N), O(N)
// Using Product Array : O(N), O(1)

#include <iostream>
#include <vector>

using std::cout;
using std::endl;
using std::vector;

// Using nested loop
vector<int> productExceptSelf(vector<int>& arr)
{
    int n = arr.size();
    vector<int> res(n, 1);

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            if (i != j) res[i] *= arr[j];
        }
    }

    return res;
}

// Using Prefix and Suffix Array
vector<int> productExceptSelf2(vector<int>& arr)
{
    int n = arr.size();
    vector<int> prefProduct(n), suffProduct(n), res(n);

    prefProduct[0] = 1;
    for (int i = 1; i < n; i++)
        prefProduct[i] = arr[i-1] * prefProduct[i-1];

    suffProduct[n-1] = 1;
    for (int j = n-2; j >= 0; j--)
        suffProduct[j] = arr[j+1] * suffProduct[j+1];

    for (int k = 0; k < n; k++)
        res[k] = prefProduct[k] * suffProduct[k];

    return res;
}

// Using Product Array : O(1) space but used division
vector<int> productExceptSelf3(vector<int>& arr)
{
    int zeros = 0, idx = -1;
    int prod = 1;
    int n = arr.size();
    vector<int> res(n, 0);


    for (int i = 0; i < n; i++) {
        if (arr[i] == 0) {
            zeros++;
            idx = i;
        }
        else 
            prod *= arr[i];
    }

    if (zeros == 0) {
        for (int i = 0; i < n; i++)
            res[i] = prod / arr[i];
    }
    else if (zeros == 1)
        res[idx] = prod;

    return res;
}

// Using Product Array : O(1) space but without using division
vector<int> productExceptSelf4(vector<int>& arr)
{
    int n = arr.size();
    vector<int> result(n, 1);

    // left product calculation
    for (int i = 1; i < n; i++) 
        result[i] = result[i-1] * arr[i-1];

    // right product calculation
    int right = 1;
    for (int i = n-1; i >= 0; i--) {
        result[i] *= right;
        right *= arr[i];
    }

    return result;
}


int main() 
{
    // vector<int> arr = {1, 2, 3, 4};
    // vector<int> arr = {1, 2, 3, 0};
    vector<int> arr = {2, 3, 4, 5};
    // vector<int> res = productExceptSelf(arr);
    // vector<int> res = productExceptSelf2(arr);
    // vector<int> res = productExceptSelf3(arr);
    vector<int> res = productExceptSelf4(arr);

    for (int val : res) 
        cout << val << " ";
    
    return 0;
}