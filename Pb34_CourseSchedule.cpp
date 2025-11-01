// === Course Schedule ===
// -- Detect if there is a cycle in Directed Graph
// -- If cycle --> false, No cycle --> true
// using DFS
// using BFS (Kahn's Algorithm) : topological sort

#include <iostream>
#include <vector>
#include <queue>

using std::cout;
using std::endl;
using std::vector;
using std::queue;
using vi = vector<int>;
using vvi = vector<vector<int>>;
using std::boolalpha;

// using DFS, BFS
class Solution {
private:
    bool hasCycle(int node, vvi& graph, vi& visit)
    {
        if (visit[node] == 1) return true;
        if (visit[node] == 2) return false;

        visit[node] = 1;
        for (int neighbor : graph[node]) {
            if (hasCycle(neighbor, graph, visit)) return true;
        }
        visit[node] = 2;

        return false;
    }
public:
    bool canFinish_dfs(int numCourses, vvi& prerequisites)
    {
        vvi graph(numCourses);   // 인접 리스트
        vi visit(numCourses, 0); // 방문 상태: 0=미방문, 1=방문 중, 2=방문 완료

        for (auto& pre : prerequisites) {
            graph[pre[1]].push_back(pre[0]);
        }
        for (int i = 0; i < numCourses; i++) {
            if (hasCycle(i, graph, visit)) return false;
        }

        return true;
    }
    bool canFinish_bfs(int numCourses, vvi& prerequisites)
    {
        vvi graph(numCourses);
        vi indegree(numCourses, 0);

        for (auto& pre : prerequisites) {
            int a = pre[0], b = pre[1];
            graph[b].push_back(a); // b -> a
            indegree[a]++;
        }
        queue<int> q;

        for (int i = 0; i < numCourses; i++) {
            if (indegree[i] == 0) q.push(i);
        }

        int visited = 0;

        while (!q.empty()) {
            int curr = q.front(); q.pop();
            visited++;

            for (int neighbor : graph[curr]) {
                indegree[neighbor]--;
                if (indegree[neighbor] == 0) q.push(neighbor);
            }
        }
        return visited == numCourses;
    }
};


// ---- //
int main() 
{
    Solution sol;
    cout << boolalpha;

    // 테스트 1
    int numCourses1 = 2;
    vvi prereq1 = {{1, 0}};
    cout << "Test 1 (Expected: 1): " << sol.canFinish_dfs(numCourses1, prereq1) << endl;

    // 테스트 2
    int numCourses2 = 2;
    vvi prereq2 = {{1, 0}, {0, 1}};
    cout << "Test 2 (Expected: 0): " << sol.canFinish_dfs(numCourses2, prereq2) << endl;

    // 테스트 3
    int numCourses3 = 4;
    vvi prereq3 = {{1, 0}, {2, 1}, {3, 2}};
    cout << "Test 3 (Expected: 1): " << sol.canFinish_dfs(numCourses3, prereq3) << endl;

    // 테스트 3-1
    int numCourses3_1 = 4;
    vvi prereq3_1 = {{1, 0}, {2, 1}, {3, 2}};
    cout << "Test 3-1 (Expected: 1): " << sol.canFinish_bfs(numCourses3_1, prereq3_1) << endl;


    // 테스트 4 (사이클 포함)
    int numCourses4 = 3;
    vvi prereq4 = {{1, 0}, {0, 2}, {2, 1}};
    cout << "Test 4 (Expected: 0): " << sol.canFinish_bfs(numCourses4, prereq4) << endl;



    return 0;
}