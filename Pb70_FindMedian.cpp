// -- Find Median from Data Stream --

#include <iostream>
#include <vector>
#include <queue>

using std::cout;
using std::endl;
using std::vector;
using std::priority_queue;
using std::greater;

// using max and min Two Heaps
class MedianFinder {
private:
    priority_queue<int> maxHeap;
    priority_queue<int, vector<int>, greater<int>> minHeap;

public:
    MedianFinder() {}

    void addNum(int num) {
        if (maxHeap.empty() || num <= maxHeap.top())
            maxHeap.push(num);
        else
            minHeap.push(num);
        
        if (maxHeap.size() > minHeap.size()+1) {
            minHeap.push(maxHeap.top());
            maxHeap.pop();
        } 
        else if (minHeap.size() > maxHeap.size()) {
            maxHeap.push(minHeap.top());
            minHeap.pop();
        }
    }

    double findMedian() {
        if (maxHeap.size() == minHeap.size())
            return (maxHeap.top() + minHeap.top()) / 2.0;
        else
            return maxHeap.top();
    }

};


/*
// for Follow up
class MedianFinder {
private:
    vector<int> count;
    int totalCount;

public:
    MedianFinder() {
        count = vector<int>(101, 0);
        totalCount = 0;
    }
    void addNum(int num) {
        count[num]++;
        totalCount++;
    }

    double findMedian() {
        int mid1 = (totalCount + 1) / 2;
        int mid2 = (totalCount % 2 == 0) ? (totalCount / 2 + 1) : mid1;

        int cumulative = 0;
        int median1 = -1, median2 = -1;

        for (int i = 0; i <= 100; i++) {
            cumulative += count[i];
            if (median1 == -1 && cumulative >= mid1) {
                median1 = i;
            }
            if (cumulative >= mid2) {
                median2 = i;
                break;
            }
        }

        return (median1 + median2) / 2.0;
    }

};
*/

int main() {
    MedianFinder mf;
    mf.addNum(1);
    mf.addNum(2);
    cout << mf.findMedian() << endl; // 1.5
    mf.addNum(3);
    cout << mf.findMedian() << endl; // 2
    mf.addNum(100);
    mf.addNum(0);
    cout << mf.findMedian() << endl; // 2
    return 0;
}