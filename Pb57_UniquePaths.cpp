// -- Unique Paths --
// Using Recursion – O(2^(n+m)) Time and O(n+m) Space
// Using Top-Down DP (Memoization) - O(m*n) Time and O(m*n) Space
// Using Bottom-Up DP (Tabulation) – O(m * n) Time and O(m * n) Space
// Using Space Optimized DP - O(n*m) Time and O(n) Space
// Using combinatorics - O(1) Time and O(1) Space

#include <iostream>
#include <vector>

using std::cout;
using std::endl;
using std::vector;

using vvi = vector<vector<int>>;

// using DP 2D
int uniquePaths_DP2D(int m, int n)
{
    vvi dp(m, vector<int>(n, 0));

    for (int j = 0; j < n; j++) dp[0][j] = 1;
    for (int i = 0; i < m; i++) dp[i][0] = 1;

    // DP relation: DP[i][j] = DP[i-1][j] + DP[i][j-1]
    for (int i = 1; i < m; i++) {
        for (int j = 1; j < n; j++)
            dp[i][j] = dp[i-1][j] + dp[i][j-1];
    }
    return dp[m-1][n-1];
}

// using DP 1D
int uniquePaths_DP1D(int m, int n)
{
    vector<int> dp(n, 1);

    // new dp[j] = before_update dp[j] + after_update dp[j-1]
    for (int i = 1; i < m; i++) {
        for (int j = 1; j < n; j++)
            dp[j] = dp[j] + dp[j - 1];
    }
    return dp[n-1];
}

// using combinatorics
int uniquePaths_combination(int m, int n)
{
    // int path = 1;
    // for (int i = n; i < (m+n-1); i++)
    // {
    //     path *= i;
    //     path /= (i-n+1);
    // }
    // return path;

    // C(N,K) = N! / (K! * (N-K)!) = N*(N-1)*...*(N-K+1) / K!
    int N = m + n - 2;
    int K = n - 1;

    int result = 1;

    if (K > N/2) K = N - K;

    for (int i = 1; i <= K; i++)
        result = result * (N - i + 1) / i;

    return result;
}

// ----- //
int main() 
{
    int m = 3;
    int n = 5;

    cout << "using DP 2D: : " << uniquePaths_DP2D(m, n) <<endl;
    cout << "using DP 1D: " << uniquePaths_DP1D(m, n) <<endl;
    cout << "using combinatorial: " << uniquePaths_combination(m, n) <<endl;
     
    return 0;
}