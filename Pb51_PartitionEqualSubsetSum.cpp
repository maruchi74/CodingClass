// -- Partition Equal Subset Sum --
// [Naive Approach] Using Recursion - O(2^n) Time and O(n) Space
// Using Top-Down DP (Memoization) - O(sum*n) Time and O(sum*n) Space
// Using Bottom-Up DP (Tabulation) - O(sum*n) Time and O(sum*n) Space
// Using Space Optimized DP - O(sum*n) Time and O(sum) Space

#include <iostream>
#include <vector>
#include <numeric> // std::accumulate

using std::cout;
using std::endl;
using std::vector;
using std::accumulate;
using vvi = vector<vector<int>>;
using vvb = vector<vector<bool>>;

// Naive approach : time - O(2^n), space - O(n)
bool isSubsetSum(int n, vector<int>& arr, int sum)
{
    if (sum == 0) return true;
    if (n == 0) return false;

    if (arr[n-1] > sum) 
        return isSubsetSum(n-1, arr, sum);

    return isSubsetSum(n-1, arr, sum) || 
           isSubsetSum(n-1, arr, sum-arr[n-1]);
}

bool equalPartition(vector<int>& arr)
{
    int sum = accumulate(arr.begin(), arr.end(), 0);

    if (sum % 2 != 0) return false;

    return isSubsetSum(arr.size(), arr, sum/2);
}

// Top-down DP : time - O(sum*n), space - O(sum*n)
bool isSubsetSum2(int n, vector<int>& arr, int sum, vvi& memo)
{
    if (sum == 0) return true;
    if (n == 0) return false;

    if (memo[n-1][sum] != -1) 
        return memo[n-1][sum];

    if (arr[n-1] > sum)
        return isSubsetSum2(n-1, arr, sum, memo);
    
    return memo[n-1][sum] = isSubsetSum2(n-1, arr, sum, memo) ||
                            isSubsetSum2(n-1, arr, sum - arr[n-1], memo);
}

bool equalPartition2(vector<int>& arr)
{
    int sum = accumulate(arr.begin(), arr.end(), 0);

    if (sum % 2 != 0) return false;

    vvi memo(arr.size(), vector<int>(sum+1, -1));

    return isSubsetSum2(arr.size(), arr, sum/2, memo);
}

// Bottom-up DP : time - O(sum*n), space - O(sum*n)
bool equalPartition3(vector<int>& arr)
{
    int sum = accumulate(arr.begin(), arr.end(), 0);
    int n = arr.size();

    if (sum % 2 != 0) return false;

    sum = sum / 2;

    vvb dp(n+1, vector<bool>(sum+1, false));

    for (int i = 0; i <= n; i++) dp[i][0] = true;
    
    for (int i = 1; i <= n; i++)
    {
        for (int j = 1; j <= sum; j++)
        {
            if (j < arr[i-1]) 
                dp[i][j] = dp[i-1][j];
            else
                dp[i][j] = dp[i-1][j] || dp[i-1][j - arr[i-1]];
        }
    }
    return dp[n][sum];
}

// Space-optimized DP : time - O(sum*n), space - O(sum)
bool equalPartition4(vector<int>& arr)
{
    int sum = accumulate(arr.begin(), arr.end(), 0);
    int n = arr.size();

    if (sum % 2 != 0) return false;

    sum = sum / 2;

    // vector<bool> prev(sum+1, false), curr(sum+1);
    // vector<bool> prev(sum+1, false), curr(sum+1, false);
    vector<bool> prev(sum+1, false);
    vector<bool> curr(sum+1, false);

    prev[0] = true;

    for (int i = 1; i <= n; i++)
    {
        for (int j = 0; j <= sum; j++)
        {
            if (j < arr[i-1]) 
                curr[j] = prev[j];
            else
                curr[j] = prev[j] || prev[j - arr[i-1]];
        }
        prev = curr;
    }

    return prev[sum];
}

// More Space-optimized DP : time - O(sum*n), space - O(sum)
bool equalPartition5(vector<int>& arr)
{
    int sum = accumulate(arr.begin(), arr.end(), 0);
    int n = arr.size();

    if (sum % 2 != 0) return false;

    int target = sum / 2;

    vector<bool> dp(target + 1, false);

    dp[0] = true;

    for (int x : arr) {
        for (int j = target; j >= x; j--) {
            dp[j] = dp[j] || dp[j - x];
        }
    }

    return dp[target];
}



int main() 
{
    // vector<int> arr = { 1, 5, 11, 5};
    vector<int> arr = { 3, 5, 11, 3};

    // if (equalPartition(arr)) 
    // if (equalPartition2(arr)) 
    // if (equalPartition3(arr)) 
    // if (equalPartition4(arr)) 
    if (equalPartition5(arr)) 
        cout << "True" << endl;
    else
        cout << "False" << endl;
    


    return 0;
}

