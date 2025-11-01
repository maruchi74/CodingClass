// -- Subsets --
// Using Backtracking - O(2^n*n^2) ? Time and O(n) Space
// Using Bit Manipulation - O(2^n*n^2) ? Time and O(1) Space
// Using iterative method

#include <iostream>
#include <vector>
#include <algorithm>
#include <functional>

using std::cout;
using std::endl;
using std::vector;
using vvi = vector<vector<int>>;
using std::sort;
using std::function;

//Using Backtracking
/*
vvi result;
vector<int> subset;

void backTrack(vector<int>& nums, int index) {
    result.push_back(subset);

    for (int i = index; i < nums.size(); i++) {
        subset.push_back(nums[i]);
        backTrack(nums, i+1);
        subset.pop_back();
    }
}

vvi subsets1(vector<int>& nums) {
    backTrack(nums, 0);
    return result;
}
*/
vvi subsets1(vector<int>& nums) {
    vvi result;
    vector<int> subset;

    function<void(int)> backtrack = [&](int index)
    {
        result.push_back(subset);

        for (int i = index; i < nums.size(); i++) {
            subset.push_back(nums[i]);
            backtrack(i+1);
            subset.pop_back();
        }
    };
    
    backtrack(0);
    return result;
}


// Using Bit Manipulation
vvi subsets2(vector<int>& arr)
{
    int n = arr.size();
    vvi res;
    // sort(arr.begin(), arr.end());

    for (int i = 0; i < (1<<n); i++)
    {
        vector<int> subset;

        for (int j = 0; j < n; j++)
        {
            if ((i & (1<<j)) != 0)
                subset.push_back(arr[j]);
        }
        res.push_back(subset);
    }

    // sort(res.begin(), res.end());
    return res;
}

// Using iterative method
vvi subsets3(vector<int>& arr)
{
    vvi res = {{}};

    for (int num : arr)
    {
        int sz = res.size();
        for (int i = 0; i < sz; i++)
        {
            vector<int> newSubset = res[i];
            newSubset.push_back(num);
            res.push_back(std::move(newSubset));
        }
    }

    return res;
}


int main() 
{
    vector<int> arr = { 1, 2, 3 };
    vvi res = subsets1(arr);
    // vvi res = subsets2(arr);
    // vvi res = subsets3(arr);
    
    cout << "[ ";
    for (int i = 0; i < res.size(); i++) 
    {
        cout << "[";
        for (int j = 0; j < res[i].size(); j++) {
            if (j > 0) cout << " ";
            cout << res[i][j];
        }
        cout << "] ";
    }
    cout << "]" << endl;

    return 0;
}