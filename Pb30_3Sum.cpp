// -- 3 Sum for distinct array --
// Naive approach : O(N^3), O(1)
// Hash Set : O(N^2), O(N)
// Sorting and Two Pointer : O(N^2), O(1)

#include <iostream>
#include <vector>
#include <algorithm>
#include <unordered_map>
#include <unordered_set>
#include <set>

using std::cout;
using std::endl;
using std::vector;
using std::sort;
using std::unordered_map;
using std::unordered_set;
using std::set;

using vvi = vector<vector<int>>;

// Naive approach : O(N^3), O(1) 
vvi findTriplets(vector<int>& arr, int target)
{
    vvi res;
    int n = arr.size();

    for (int i = 0; i < n-2; i++)
    {
        for (int j = i+1; j < n-1; j++)
        {
            for (int k = j+1; k < n; k++)
            {
                if (arr[i]+arr[j]+arr[k] == target)
                    res.push_back({arr[i], arr[j], arr[k]});
            }
        }
    }
    return res;
    
}


// O(N^2), O(N) : using hash map 
vvi findTriplets2(vector<int>& arr, int target)
{
    int n = arr.size();
    set<vector<int>> resSet;

    for (int i = 0; i < n; i++) {
        unordered_set<int> s;
        for (int j = i+1; j < n; j++) {
            int complement = target - arr[i] - arr[j];

            if (s.find(complement) != s.end()) {
                vector<int> curr = {arr[i], arr[j], complement};
                sort(curr.begin(), curr.end());
                resSet.insert(curr);
            }
            s.insert(arr[j]);
        }
    }
    return vvi(resSet.begin(), resSet.end());
}

// O(N^2), O(1) : using two pointers
vvi findTriplets3(vector<int>& arr, int target)
{
    vvi res;
    
    sort(arr.begin(), arr.end());

    int n = arr.size();
    for (int i = 0; i < n-2; i++)
    {
        if (i > 0 && arr[i] == arr[i-1]) continue; // remove duplicate

        int left = i + 1, right = n - 1;
        int goal = target - arr[i];

        while (left < right)
        {
            int sum = arr[left] + arr[right];

            if (sum == goal)
            {
                res.push_back({arr[i], arr[left], arr[right]});
                left++;
                right--;
                while (left < right && arr[left] == arr[left+1]) left++;
                while (left < right && arr[right] == arr[right-1]) right--;
            }
            else if (sum < goal)
                left++;
            else 
                right--;
        }
    }
    return res;
}

// ----- //
int main() 
{
    vector<int> arr = {0, -1, 2, -3, 1};
    // int target = -2;
    int target = 0;

    // vector<vector<int>> ans = findTriplets(arr, target);
    vector<vector<int>> ans = findTriplets2(arr, target); 
    // for(vector<int> triplet : ans)
    //     cout << triplet[0] << " " << triplet[1] << " " << triplet[2] << endl;
      
       
    // vector<vector<int>> ans = findTriplets3(arr, target);

    for (int i = 0; i < ans.size(); i++)
        cout << ans[i][0] << " " << ans[i][1] << " " << ans[i][2] << endl;

    return 0;
}