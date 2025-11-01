// -- Stock Buy and Sell :
// Naive O(n^2) 
// Traversal O(n) --

#include <iostream>
#include <vector>
#include <algorithm>

using std::cout;
using std::endl;
using std::vector;
using std::max;
using std::min;

int maxProfit_naive(const vector<int>& prices)
{
    int n = prices.size();
    int res = 0;
    for (int i = 0; i < n-1; i++)
    {
        for (int j = i+1; j < n; j++)
            res = max(res, prices[j] - prices[i]);
    }

    return res;
}

int maxProfit_traversal(const vector<int>& prices)
{
    int res = 0;
    int minSoFar = prices[0];

    for (int i = 1; i < prices.size(); i++)
    {
        minSoFar = min(minSoFar, prices[i]);
        res = max(res, prices[i] - minSoFar);
    }

    return res;
}

int maxProfit_traversal2(const vector<int>& prices)
{
    int minPrice = INT_MAX;
    int maxProfit = 0;

    for (int price : prices) {
        if (price < minPrice)
            minPrice = price;
        else
            maxProfit = max(maxProfit, price - minPrice);
    }

    return maxProfit;
}

int main()
{
    // vector<int> prices = {7, 10, 1, 3, 6, 9, 2};
    // vector<int> prices = {10, 9, 8, 7, 6, 5, 4};
    vector<int> prices = {7, 10, 1, 3, 6, 9, 2};
    cout << "result from naive approach: " << maxProfit_naive(prices) << endl;
    cout << "result from naive one-time pass: " << maxProfit_traversal(prices) << endl;
    cout << "result2 from naive one-time pass: " << maxProfit_traversal2(prices) << endl;

    return 0;
}