// == Combination Sum ==
// using backtracking

#include <iostream>
#include <vector>
#include <algorithm>

using std::cout;
using std::endl;
using std::vector;
using vi = vector<int>;
using vvi = vector<vector<int>>;
using std::sort;

void backTrack(vi& arr, int remSum, vi& cur, vvi& res, int idx)
{
    if (remSum == 0)
    {
        res.push_back(cur);
        return;
    }
    if (remSum < 0 || idx >= arr.size()) return;

    cur.push_back(arr[idx]);
    backTrack(arr, remSum-arr[idx], cur, res, idx);
    cur.pop_back();
    backTrack(arr, remSum, cur, res, idx+1);
}

vvi combinationSum(vi& arr, int target)
{
    sort(arr.begin(), arr.end());
    vi cur;
    vvi res;
    backTrack(arr, target, cur, res, 0);

    return res;
}

int main() {
    vector<int> arr = {2, 4, 6, 8};
    int target = 8;

    vvi res = combinationSum(arr, target);

    for (vector<int> &v : res) {
        for (int i : v) {
            cout << i << " ";
        }
        cout << endl;
    }

    return 0;
}