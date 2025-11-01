// -- Insert Interval assuming sorted --
// Naive O(NlogN)
// Contiguous interval merging O(N)

#include <iostream>
#include <vector>
#include <algorithm>

using std::cout;
using std::endl;
using std::vector;
using std::max;
using std::min;
using vi = vector<int>;
using vvi = vector<vector<int>>;


vvi mergeOverlap(vvi& intervals)
{
    sort(intervals.begin(), intervals.end());
    vvi res;

    res.push_back(intervals[0]);

    for (int i = 1; i < intervals.size(); i++)
    {
        vi& last = res.back();
        vi& curr = intervals[i];

        if (curr[0] <= last[1]) 
            last[1] = max(last[1], curr[1]);
        else 
            res.push_back(curr);
    }

    return res;
}
// O(NlogN)
vvi insertInterval(vvi& intervals, vi& newInterval)
{
    intervals.push_back(newInterval);
    return mergeOverlap(intervals);
}

// O(N)
vvi insertInterval2(vvi& intervals, vi& newInterval)
{
    vvi res;
    int i = 0;
    int n = intervals.size();

    while (i < n && intervals[i][1] < newInterval[0])
    {
        res.push_back(intervals[i]);
        i++;
    }

    while (i < n && intervals[i][0] <= newInterval[1])
    {
        newInterval[0] = min(newInterval[0], intervals[i][0]);
        newInterval[1] = max(newInterval[1], intervals[i][1]);
        i++;
    }
    res.push_back(newInterval);

    while (i < n)
    {
        res.push_back(intervals[i]);
        i++;
    }

    return res;
}

vvi insertInterval3(vvi& intervals, vi& newInterval)
{
    vvi result;
    
    for (auto& interval : intervals) {
        // Case 1: current interval is completely before newInterval
        if (interval[1] < newInterval[0]) {
            result.push_back(interval);
        }
        // Case 2: current interval is completely after newInterval
        else if (interval[0] > newInterval[1]) {
            result.push_back(newInterval);
            newInterval = interval;
        }
        // Case 3: intervals overlap -> merge
        else {
            newInterval[0] = min(newInterval[0], interval[0]);
            newInterval[1] = max(newInterval[1], interval[1]);
        }
    }

    result.push_back(newInterval);
    return result;
}

// ---- //
int main()
{
    vvi intervals = {{1, 3}, {4, 5}, {6, 7}, {8, 10}};
    vi newInterval = {5, 6};

    // vvi res = insertInterval(intervals, newInterval);
    // vvi res = insertInterval2(intervals, newInterval);
    vvi res = insertInterval3(intervals, newInterval);

    cout << "[ ";
    for (vi interval : res) {
        cout << "[" << interval[0] << "," << interval[1] << "] ";
    }
    cout << "]" << endl;

    return 0;
}
