// -- Merge Intervals --
// O(N^2)
// O(NlogN)

#include <iostream>
#include <vector>
#include <algorithm>

using std::cout;
using std::endl;
using std::vector;
using vvi = vector<vector<int>>;
using std::sort;
using std::max;

vvi mergeOverlap(vvi& arr)
{
    int n = arr.size();

    sort(arr.begin(), arr.end());
    vvi res;

    for (int i = 0; i < n; i++)
    {
        int start = arr[i][0];
        int end = arr[i][1];

        if (!res.empty() && res.back()[1] >= end) continue;

        for (int j = 1+i; j < n; j++)
        {
            if (arr[j][0] <= end) 
                end = max(end, arr[j][1]);
        }
        res.push_back({start, end});
    }
    return res;
}

// O(N*logN)
vvi mergeOverlap2(vvi& arr)
{
    if (arr.empty()) return {};
    
    sort(arr.begin(), arr.end());

    vvi res;
    res.push_back(arr[0]);

    for (int i = 1; i < arr.size(); i++)
    {
        vector<int>& last = res.back();
        vector<int>& curr = arr[i]; // correction

        if (curr[0] <= last[1])
            last[1] = max(last[1], curr[1]);
        else
            res.push_back(curr);
    }
    
    return res;
}


int main()
{
    vvi arr = {{7, 8}, {1, 5}, {2, 4}, {4, 6}};

    // vvi res = mergeOverlap(arr);
    // for (auto interval : res)
    //     cout << interval[0] << " " << interval[1] << endl;
    
    vvi res = mergeOverlap2(arr);
    for (vector<int>& interval : res)
        cout << interval[0] << " " << interval[1] << endl;

    return 0;
}
