// -- Contains Duplicate --
// O(N^2), O(1) - Nested loop
// O(N), O(N) - HashSet
// O(N*logN), O(1) - Sorting

#include <iostream>
#include <vector>
#include <unordered_set>
#include <algorithm>

using std::cout;
using std::endl;
using std::vector;
using std::unordered_set;
using std::sort;

// Nested loop approach - O(N^2) and O(1)
bool checkDuplicates1(vector<int>& arr)
{
    int n = arr.size();
    for (int i = 0; i < n-1; i++)
    {
        for (int j = i+1; j < n; j++)
        {
            if (arr[i] == arr[j]) 
                return true;
        }
    }

    return false;
}

// using HashSet - O(N) and O(N)
bool checkDuplicates2(vector<int>& arr)
{
    int n = arr.size();
    unordered_set<int> st;

    for (int i = 0; i < n; i++)
    {
        // if (st.find(arr[i]) != st.end())
        if (st.count(arr[i]))
            return true;
        else
            st.insert(arr[i]);
    }

    return false;
}

// using Sort - O(NlogN) and O(1)
bool checkDuplicates3(vector<int>& arr)
{
    int n = arr.size();
    sort(arr.begin(), arr.end());

    for (int i = 1; i < n; i++)
    {
        if (arr[i] == arr[i-1])
            return true;
    }

    return false;
}

int main()
{
    vector<int> arr{4, 5, 6, 7, 4};

    cout << (checkDuplicates1(arr) ? "true" : "false") << endl;
    cout << (checkDuplicates2(arr) ? "true" : "false") << endl;
    cout << (checkDuplicates3(arr) ? "true" : "false") << endl;

    return 0;
}