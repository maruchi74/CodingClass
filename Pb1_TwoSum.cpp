// -- Two Sum : 1- O(N^2), 2- O(NLogN) or hashmap 1- O(N) --
#include <iostream>
#include <vector>
#include <unordered_map>
// #include <algorithm>

using std::cout;
using std::endl;
using std::vector;
// using std::sort;
using std::unordered_map;
using std::pair;

using pii = pair<int, int>;


pii twoSum_hash(const vector<int>& arr, int target)
{
    unordered_map<int, int> mp;

    for (int i = 0; i < arr.size(); i++)
    {
        int complement = target - arr[i];
        // if (mp.find(complement) != mp.end())
        if (mp.count(complement))
            return {mp[complement], i};

        mp[arr[i]] = i;
    }

    return {-1, -1};   
}


int main()
{
    // vector<int> arr = {0, -1, 2, -3, 1};
    // int target = -2;

    vector<int> arr = {1, 3, 5, 10, 25};
    int target = 13;

    auto [i, j] = twoSum_hash(arr, target);

    if (i != -1)
        cout << "Indices: [" << i << ", "<< j << "]" << endl;
    else
        cout << "No two sum found." << endl;


    return 0;
}

