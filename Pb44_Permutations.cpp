// -- Permutations --
// Heap's algo - no backtracking, no stl, no recursion : O(N*N!)
// Heap's algo - with recursion : O(N*N!)
// with stl
// using backtracking

#include <iostream>
#include <vector>
#include <algorithm>

using std::endl;
using std::cout;
using std::vector;
using std::swap;
using std::next_permutation;
using std::sort;

using vvi = vector<vector<int>>;

// Backtracking (swap in-place)
void backtrack(vector<int>& nums, int start, vvi& result)
{
    if (start == nums.size()) {
        result.push_back(nums);
        return;
    }

    for (int i = start; i < nums.size(); i++) {
        swap(nums[start], nums[i]);
        backtrack(nums, start+1, result);
        swap(nums[start], nums[i]);
    }
}

vvi permute_backtrack(vector<int>& nums)
{
    vvi result;
    backtrack(nums, 0, result);
    return result;
}


// using Heap's Algorithm with recursion
void heapPermutationRecursive(vector<int>& nums, int size)
{
    if (size == 1)
    {
        for (int x: nums) cout << x << " ";
        cout << endl;
        return;
    }
    for (int i = 0; i < size; i++)
    {
        heapPermutationRecursive(nums, size-1);

        if (size % 2 == 1) 
            swap(nums[0], nums[size-1]);
        else
            swap(nums[i], nums[size-1]); 
    }
}

// using Heap's Algorithm without recursion
void printPermutation(const vector<int>& nums)
{
    for (int x : nums) cout << x << " ";
    cout << endl;
}

void heapPermutationIterative(vector<int> nums)
{
    int n = nums.size();
    vector<int> c(n, 0);

    printPermutation(nums);

    int i = 0;
    while (i < n)
    {
        if (c[i] < i)
        {
            if (i % 2 == 0) 
                swap(nums[0], nums[i]);
            else 
                swap(nums[c[i]], nums[i]);
            
            printPermutation(nums);
            c[i]++;
            i = 0;
        }
        else 
        {
            c[i] = 0;
            i++;
        }
    }
}

// using optimized factorial number system
void getKthPermutation(const vector<int>& nums, int k, const vector<int>& fact)
{
    int n = nums.size();
    vector<bool> used(n, false);

    for (int i = n; i >= 1; i--)
    {
        int idx = k / fact[i-1];
        k %= fact[i-1];

        int cnt = -1;
        for (int j = 0; j < n; j++)
        {
            if (!used[j]) cnt++;
            if (cnt == idx)
            {
                cout << nums[j] << " ";
                used[j] = true;
                break;
            }
        }
    }
    cout << endl;
}

void backTrack(vector<int>& nums, vector<bool>& used, vector<int>& current)
{
    if (current.size() == nums.size())
    {
        for (int x : current) cout << x << " ";
        cout << endl;
        return;
    }

    for (int i = 0; i < nums.size(); i++)
    {
        if (used[i]) continue;
        used[i] = true;
        current.push_back(nums[i]);
        backTrack(nums, used, current);
        current.pop_back();
        used[i] = false;
    }
}

int main() 
{
    vector<int> nums = {1, 2, 3};
    int n = nums.size();

    vvi res = permute_backtrack(nums);
    for (auto& p : res) {
        for (int x : p) cout << x << " ";
        cout << endl;
    }

    // heapPermutationRecursive(nums, n);
    // heapPermutationIterative(nums);

    // // factorial table
    // vector<int> fact(n, 1);
    // for (int i = 1; i < n; i++) fact[i] = fact[i - 1] * i;

    // int total = fact[n - 1] * n; // n!
    // for (int k = 0; k < total; k++)
    //     getKthPermutation(nums, k, fact);

    // // backtracking
    // vector<bool> used(nums.size(), false);
    // vector<int> current;

    // backTrack(nums, used, current);

    // // using stl
    // sort(nums.begin(), nums.end());
    // do 
    // {
    //     for (int x : nums) cout << x << " ";
    //     cout << endl;
    // } while ( next_permutation(nums.begin(), nums.end()) ) ;

    return 0;
}

