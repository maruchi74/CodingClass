// -- Find K closest Points to the Origin --
// NlogN 
// NlogK

#include <iostream>
#include <queue>
#include <vector>
#include <algorithm>

using std::cout;
using std::endl;
using std::queue;
using std::vector;
using std::sort;
using std::pair;
using std::priority_queue;

using vvi = vector<vector<int>>;

// O(NlogN), O(N) ?
static int squaredDis(vector<int>& point)
{
    return point[0] * point[0] + point[1] * point[1];
}

static bool cmp(vector<int>& p1, vector<int>& p2)
{
    return squaredDis(p1) <= squaredDis(p2);
}

vvi kCloest(vvi& points, int k)
{
    sort(points.begin(), points.end(), cmp);
    return vvi (points.begin(), points.begin() + k);
}

// using Priority Queue : O(NlogK), O(K)
vvi kCloest2(vvi& points, int k)
{
    priority_queue<pair<int, vector<int>>> maxHeap;

    for (int i = 0; i < points.size(); i++) {
        int dist = squaredDis(points[i]);

        if (maxHeap.size() < k)
            maxHeap.push({dist, points[i]});
        else {
            if (dist < maxHeap.top().first) {
                maxHeap.pop();
                maxHeap.push({dist, points[i]});
            }
        }
    }
    
    vvi res;
    while (!maxHeap.empty()){
        res.push_back(maxHeap.top().second);
        maxHeap.pop();
    }
    // sort in ascending order -- optional
    std::reverse(res.begin(), res.end());

    return res;
}


int main()
{
    vvi points = {{1,3}, {-2,2}, {5,-1}, {3,2}, {1,1}};
    int k = 3;

    // vvi result = kCloest(points, k);
    vvi result = kCloest2(points, k);

    for (vector<int> point : result)
        cout << "[" << point[0] << ", " << point[1] << "] ";
    cout << endl;


    return 0;
}
