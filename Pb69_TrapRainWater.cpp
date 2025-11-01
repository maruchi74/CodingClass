// == Trapping Rain Water ==
// Naive approach - O(n^2) Time and O(1) Space
// Prefix and suffix max for each index - O(n) Time and O(n) Space
// -- Using Two Pointers - O(n) Time and O(1) Space
// -- Using Stack - O(n) Time and O(n) Space

#include <iostream>
#include <vector>
#include <algorithm>
#include <stack>

using std::cout;
using std::endl;
using std::vector;
using std::max;
using std::min;
using std::stack;
using std::pair;

// naive approach
int maxWater0(vector<int>& arr) {
    int res = 0;
    for (int i = 1; i < arr.size()-1; i++) {
        
        int left = arr[i];
        for (int j = 0; j < i; j++) 
            left = max(left, arr[j]);

        int right = arr[i];
        for (int j = i + 1; j < arr.size(); j++)
            right = max(right, arr[j]);

        res += ( min(left, right) - arr[i] );
    }
    return res;
}

// using prefix and suffix
int maxWater1(vector<int>& arr) {
    int n = arr.size();

    vector<int> left(n), right(n);
    int res = 0;

    left[0] = arr[0];
    for (int i = 1; i < n; i++)
        left[i] = max(left[i-1], arr[i]);
    
    right[n-1] = arr[n-1];
    for (int i = n-2; i >= 0; i--)
        right[i] = max(right[i+1], arr[i]);
    
    for (int k = 1; k < n-1; k++) {
        int minOf2 = min(left[k], right[k]);
        res += minOf2 - arr[k];
    }

    return res;
}

// -- using two pointers - O(n) Time and O(1) Space
int maxWater2(vector<int>& arr) {
    int left = 1;
    int right = arr.size() - 2;

    int lMax = arr[left-1];
    int rMax = arr[right+1];

    int res = 0;
    while (left <= right) {
        if (rMax <= lMax) {
            res += max(0, rMax - arr[right]);
            rMax = max(rMax, arr[right]);
            right -= 1;
        }
        else {
            res += max(0, lMax - arr[left]);
            lMax = max(lMax, arr[left]);
            left += 1;
        }
    }
    return res;
}

// -- using stack - O(n) Time and O(n) Space
// monotonic stack : increasing or decreasing
// stack stores index 
int maxWater3(vector<int>& arr) {
    stack<int> st;
    int res = 0;
    for (int i = 0; i < arr.size(); i++) {

        while (!st.empty() && arr[st.top()] < arr[i]) {
            int pop_height = arr[st.top()];
            st.pop();

            if (st.empty()) break;

            int distance = i - st.top() - 1;
            int water = min(arr[st.top()], arr[i]) - pop_height;
            res += distance * water;
        }
        st.push(i);
    }

    return res;
}

// more easy to read using two stack : monotonic decreasing
int maxWater4(vector<int>& arr) {
    stack<pair<int, int>> st; // {index, height}
    int res = 0;

    for (int i = 0; i < arr.size(); i++) {
        int currHeight = arr[i];

        while (!st.empty() && st.top().second < currHeight) {
            auto [midIdx, midHeight] = st.top();
            st.pop();

            if (st.empty()) break;

            auto [leftIdx, leftHeight] = st.top();

            int width = i - leftIdx - 1;
            int height = min(leftHeight, currHeight) - midHeight;
            res += width * height;
        }

        st.push({i, currHeight});
    }
    return res;
}

// ----- //
int main() 
{
    // vector<int> arr = { 2, 1, 5, 3, 1, 0, 4 };
    vector<int> arr = { 12, 42, 31, 26, 54, 23, 18, 43 };
    cout << maxWater0(arr) << endl;
    cout << maxWater1(arr) << endl;
    cout << maxWater2(arr) << endl;
    cout << maxWater3(arr) << endl;
    cout << maxWater4(arr) << endl;

    return 0;
}