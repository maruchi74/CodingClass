// -- Max Profit in Job Scheduling --
// weighted interval scheduling using DP + Binary Search

#include <iostream>
#include <vector>

using namespace std;
using vvi = vector<vector<int>>;
using vi = vector<int>;

struct Job {
    int start, end, profit;
};

int jobScheduling(vi& startTime, vi& endTime, vi& profit) {
    int n = startTime.size();
    vector<Job> jobs(n);

    for (int i = 0; i < n; i++) {
        jobs[i] = {startTime[i], endTime[i], profit[i]};
    }

    sort( jobs.begin(), jobs.end(), 
        [](auto &a, auto &b) {return a.end < b.end;} );
    
    vector<int> ends;
    for (auto &job : jobs) ends.push_back(job.end);

    vector<int> dp(n);
    dp[0] = jobs[0].profit;

    for (int i = 1; i < n; i++) {
        int includeProfit = jobs[i].profit;

        int idx = upper_bound(ends.begin(), ends.end(), jobs[i].start) 
                    - ends.begin() - 1;
        if (idx >= 0) includeProfit += dp[idx];

        dp[i] = max(dp[i-1], includeProfit); 
    }

    return dp[n-1];
}

// code from ChatGPT 
int jobScheduling2(vi& startTime, vi& endTime, vi& profit) {
    int n = startTime.size();
    vvi jobs(n);

    for (int i = 0; i < n; i++) {
        jobs[i] = {startTime[i], endTime[i], profit[i]};
    }

    sort( jobs.begin(), jobs.end(), 
        [](auto &a, auto &b) {return a[1] < b[1];} );
    
    vi dp(n);
    dp[0] = jobs[0][2];

    for (int i = 1; i < n; i++) {
        int includeProfit = jobs[i][2];
        // binary search for non-overlapping job
        int l = 0, r = i-1, idx = -1;
        while (l <= r) {
            int m = (l + r) / 2;
            if (jobs[m][1] <= jobs[i][0]) {
                idx = m;
                l = m+1;
            }
            else r = m - 1;
        }
        if (idx != -1) includeProfit += dp[idx];
        dp[i] = max(dp[i-1], includeProfit); 
    }

    return dp[n-1];
}


int main() {
    vector<int> start1 = {1,2,3,3};
    vector<int> end1   = {3,4,5,6};
    vector<int> profit1= {50,10,40,70};
    cout << jobScheduling(start1, end1, profit1) << endl; // 120
    cout << jobScheduling2(start1, end1, profit1) << endl; // 120

    vector<int> start2 = {1,2,3,4,6};
    vector<int> end2   = {3,5,10,6,9};
    vector<int> profit2= {20,20,100,70,60};
    cout << jobScheduling(start2, end2, profit2) << endl; // 150
    cout << jobScheduling2(start2, end2, profit2) << endl; // 150

    vector<int> start3 = {1,1,1};
    vector<int> end3   = {2,3,4};
    vector<int> profit3= {5,6,4};
    cout << jobScheduling(start3, end3, profit3) << endl; // 6
    cout << jobScheduling2(start3, end3, profit3) << endl; // 6
}