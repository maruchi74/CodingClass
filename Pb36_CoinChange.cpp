// -- Coin Change : Min. coins to make sum --
// Using recursion : O(N^sum), O(sum)
// Top-Down DP : O(N*sum), O(N*sum) - using recursion
// Bottom-Up DP : O(N*sum), O(N*sum)
// Space Optimized DP : O(N*sum), O(sum) - using BottomUP DP

#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>

using std::cout;
using std::endl;
using std::vector;
using vi = vector<int>;
using vvi = vector<vector<int>>;
using std::min;

// Using Recursion
int minCoinsRecur(int i, int sum, vi& coins)
{
    if (sum == 0) return 0;
    if (sum < 0 || i == coins.size()) return INT_MAX;

    int take = INT_MAX;

    take = minCoinsRecur(i, sum - coins[i], coins);
    if (take != INT_MAX) take++;
    
    int noTake = minCoinsRecur(i+1, sum, coins);

    return min(take, noTake);
}

int minCoins(vi& coins, int sum)
{
    int res = minCoinsRecur(0, sum, coins);
    return res != INT_MAX ? res : -1;
}

// Top-Down DP 
int minCoinsRecur_TDDP(int i, int sum, vi& coins, vvi& memo)
{
    if (sum == 0) return 0;
    if (sum < 0 || i == coins.size()) return INT_MAX;

    if (memo[i][sum] != -1) return memo[i][sum];

    int take = INT_MAX;

    take = minCoinsRecur_TDDP(i, sum - coins[i], coins, memo);
    if (take != INT_MAX) take++;
    
    int noTake = minCoinsRecur_TDDP(i+1, sum, coins, memo);

    return memo[i][sum] = min(take, noTake);
}

int minCoins_TDDP(vi& coins, int sum)
{
    vvi memo(coins.size(), vi(sum+1, -1));
    int res = minCoinsRecur_TDDP(0, sum, coins, memo);
    return res != INT_MAX ? res : -1;
}

// Bottom-UP DP : O(n*sum) Time and O(n*sum) Space
/*
The dynamic programming relation : 
if (sum-coins[i]) is greater than 0, 
    then dp[i][sum] = min(1+dp[i][sum-coins[i]], dp[i+1][sum])
else dp[i][sum] = dp[i+1][sum].
*/
int minCoins_BUDP(vi& coins, int sum)
{
    int n = coins.size();
    vvi dp(n+1, vi(sum+1, INT_MAX));

    // Base case: sum = 0 → 0 coins needed
    for (int i = 0; i <= n; i++) dp[i][0] = 0;

    for (int i = n-1; i >= 0; i--) {
        for (int j = 1; j <= sum; j++) {
            int take = INT_MAX, noTake = INT_MAX;

            // when take coins[i]
            if (j - coins[i] >= 0 && dp[i][j-coins[i]] != INT_MAX)
                take = dp[i][j-coins[i]] + 1;

            // when not take coin
            if (dp[i+1][j] != INT_MAX) 
                noTake = dp[i+1][j];

            dp[i][j] = min(take, noTake);
        }
    }
    if (dp[0][sum] != INT_MAX) return dp[0][sum];
    return -1;
}

// Space Optimzed DP : O(n*sum) Time and O(sum) Space
int minCoins_SODP(vi& coins, int sum)
{
    vi dp(sum+1, INT_MAX);
    dp[0] = 0; // Base case: sum = 0 → 0 coins needed

    for (int coin : coins) {
        for (int j = coin; j <= sum; j++) {
            if (dp[j - coin] != INT_MAX)
                dp[j] = min(dp[j], dp[j - coin] + 1);
        }
    }

    return dp[sum] == INT_MAX ? -1 : dp[sum];
}

// Space Optimized DP

int main() 
{
    vi coins =  {9, 6, 5, 1};
    int sum = 19;

    // cout << minCoins(coins, sum) << endl;
    // cout << minCoins_TDDP(coins, sum) << endl;
    cout << "Bottom UP DP: " << minCoins_BUDP(coins, sum) << endl;
    cout << "Space Opt. DP: " << minCoins_SODP(coins, sum) << endl;

    return 0;
}