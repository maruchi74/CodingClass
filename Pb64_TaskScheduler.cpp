// -- Task Scheduler --

#include <iostream>
#include <vector>
#include <algorithm>
#include <queue>
#include <unordered_map>

using std::cout;
using std::endl;
using std::vector;
using std::sort;
using std::max;
using vi = vector<int>;

using namespace std;

// using Greedy and Heap
int leastInterval(vector<char>& tasks, int n)
{
    if (n == 0) return tasks.size();
    
    vector<int> freq(26, 0);
    for (char c : tasks) freq[c - 'A']++;

    priority_queue<int> pq;
    for (int f : freq) if (f > 0) pq.push(f);

    int time = 0;

    while (!pq.empty()) {
        int k = n + 1;
        vector<int> used;

        for (int i = 0; i < k && !pq.empty(); i++) {
            int topCount = pq.top(); pq.pop();
            used.push_back(topCount - 1);
        }

        for (int rem : used) if (rem > 0) pq.push(rem);

        if (pq.empty()) time += used.size();
        else time += k;
    }

    return time;  
}


// using math formula : O(n) 
int leastInterval2(vector<char>& tasks, int n)
{
    vector<int> freq(26, 0);
    for (char t : tasks) freq[t - 'A']++;

    sort(freq.begin(), freq.end());
    int maxFreq = freq[25];
    int countMax = 0;
    for (int i = 25; i >=0; i--)
    {
        if (freq[i] == maxFreq) countMax++;
        else break;
    }

    int partCount = maxFreq - 1;
    int partLength = n + 1;
    int emptySlots = partCount * partLength + countMax;

    return max((int)tasks.size(), emptySlots);
}

int main() 
{
    vector<char> tasks1 = {'A','A','A','B','B','B'};
    int n1 = 2;
    cout << "Example 1: " << leastInterval(tasks1, n1) << endl; // 8
    cout << "Example 1: " << leastInterval2(tasks1, n1) << endl; // 8

    vector<char> tasks2 = {'A','C','A','B','D','B'};
    int n2 = 1;
    cout << "Example 2: " << leastInterval(tasks2, n2) << endl; // 6
    cout << "Example 2: " << leastInterval2(tasks2, n2) << endl; // 6

    vector<char> tasks3 = {'A','A','A','B','B','B'};
    int n3 = 3;
    cout << "Example 3: " << leastInterval(tasks3, n3) << endl; // 10
    cout << "Example 3: " << leastInterval2(tasks3, n3) << endl; // 10

    return 0;
}

