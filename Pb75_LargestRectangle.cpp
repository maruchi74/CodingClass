// == Largest Rectangle in Histogram ==
// By Precomputing Previous and Next Smaller - O(n) Time and O(n) Space
// -- monotonic increasing stack
// Using Single Stack - O(n) Time and O(n) Space
// Using Divide and Conquer - O(n × log n) Time

#include <iostream>
#include<stack>
#include<vector>

using namespace std;

// single stack - two pass
int getMaxArea(vector<int>& arr) {

    int n = arr.size();
    stack<int> s;
    int res = 0;
    int tp, curr;

    for (int i = 0; i < n; i++) {

        // while (!s.empty() && arr[s.top()] >= arr[i]) {
        while (!s.empty() && arr[i] <= arr[s.top()]) {
            tp = s.top();
            s.pop();

            int width = s.empty() ? i : i - s.top() -1;
            res = max(res, arr[tp]*width);
        }

        s.push(i);
    }

    while (!s.empty()) {
        tp = s.top();
        s.pop();
        curr = arr[tp] *(s.empty() ? n : n - s.top() -1);
        res = max(res, curr);
    }
    return res;
}

// single stack - more simplified version
int getMaxArea2(vector<int>& arr) {

    stack<int> s;
    int n = arr.size();
    int maxArea = 0;

    for (int i = 0; i <= n; i++) {
        int h = (i == n ? 0 : arr[i]);

        while (!s.empty() && h < arr[s.top()]) {
            int height = arr[s.top()];
            s.pop();
            int width = s.empty() ? i : (i - s.top() - 1);
            maxArea = max(maxArea, height * width);
        }
        s.push(i);
    }
    return maxArea;
}



int main() {
    vector<int> arr = {60, 20, 50, 40, 20, 50, 60};

    cout << getMaxArea(arr) << endl;
    cout << getMaxArea2(arr) << endl;

    return 0;
}