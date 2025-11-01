// -- Climbing Stairs -- : 
// O(2^N) - Recursion,
// O(N) - Top-Down DP
// O(N) - Botton-Up DP
// O(N), O(1) - Space Optimized DP 
// O(LogN) - Matrix Exponential

#include <iostream>
#include <vector>

using std::cout;
using std::endl;
using std::vector;
using vi = vector<int>;
using vvi = vector<vector<int>>;

// -------------
int countWays_rec(int n)
{
    if (n == 0 || n == 1) return 1;

    return countWays_rec(n-1) + countWays_rec(n-2); //
}

// -------------
int DP_rec(int n, vi& memo)
{
    if ( n == 0 || n ==1) return 1;
    if (memo[n] != -1) return memo[n];

    return memo[n] = DP_rec(n-1, memo) + DP_rec(n-2, memo);
}

int countWays_DP_topdown(int n)
{
    vi memo(n+1, -1);
    return DP_rec(n, memo);
}

// ------------
int countWays_DP_bottomup(int n)
{
    vi dp(n+1, 0);

    dp[0] = 1;
    dp[1] = 1;

    for (int i = 2; i <= n; i++)
        dp[i] = dp[i-1] + dp[i-2];
    
    return dp[n];
}

// -----space complexity O(1) ------
int countWays_DP_optimal(int n)
{

    int dp_n_1 = 1;
    int dp_n_2 = 1;
    int curr = 1;

    for (int i = 2; i <= n; i++)
    {
        curr = dp_n_1 + dp_n_2;
        dp_n_2 = dp_n_1;
        dp_n_1 = curr;
    }

    // return dp_n_1;
    return curr;
}

// ------ time complexity: O(log n) ------
// fn: mulitply, power, countWay_matrix 

vvi multiply(const vvi& a, const vvi& b)
{
    vvi res(2, vi(2));

    // Matrix Multiplication
    // res[0][0] = a[0][0] * b[0][0] + a[0][1] * b[1][0];
    // res[0][1] = a[0][0] * b[0][1] + a[0][1] * b[1][1];
    // res[1][0] = a[1][0] * b[0][0] + a[1][1] * b[1][0];
    // res[1][1] = a[1][0] * b[0][1] + a[1][1] * b[1][1];
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 2; j++) {
            res[i][j] = 0;
            for (int k = 0; k < 2; k++) {
                res[i][j] += a[i][k] * b[k][j];
            }
        }
    }
    return res;     
}
vvi matrixPow(vvi& m, int expo)
{
    // Initialize result with identity matrix
    vvi res = {{1, 0}, {0, 1}};

    while (expo > 0)
    {
        // if (expo & 1) res = multiply(res, m);
        if (expo % 2 == 1) res = multiply(res, m);

        m = multiply(m, m);
        // expo >>= 1;
        expo /= 2;
    }
    return res;
}
int countWay_matrix (int n)
{
    if ( n == 0 || n == 1) return 1;
    
    // transition matrix
    vvi m = {{1, 1}, {1, 0}};

    vvi res = matrixPow(m, n);

    return res[0][0];
}

// re-write the code above O(log n) with function and lambda
// ???


// ----- //
int main()
{
    int n = 10;

    // cout << countWays_rec(n);

    cout << "DP top-down approach: " << countWays_DP_topdown(n) << endl;
    cout << "DP bottom up approach: " << countWays_DP_bottomup(n) << endl;
    cout << "DP optimal approach: " << countWays_DP_optimal(n) << endl;

    cout << "Matrix exponential: " << countWay_matrix(n);
    

    return 0;
}

