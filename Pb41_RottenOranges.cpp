// === Rotting Oranges ===
// 0: empty, 1: fresh, 2: rotten
// Using DFS O(N*M), O(1)
// Using BFS O(N*M), O(N*M)

#include <iostream>
#include <vector>
#include <algorithm>
#include <queue>

using std::cout;
using std::endl;
using std::vector;
using vvi = vector<vector<int>>;
using std::max;
using std::queue;

// using DFS
void dfs(vvi& mat, int i, int j, int time)
{
    int n = mat.size();
    int m = mat[0].size();

    if (i < 0 || i >= n || j < 0 || j >= m) return;
    if (mat[i][j] == 0) return;
    if ( mat[i][j] > 1 && mat[i][j] < time) return; // <------

    mat[i][j] = time;

    const vvi directions = {{1, 0}, {0, 1}, {-1, 0}, {0, -1}};

    for (const auto& dir : directions) {
        int x = i + dir[0];
        int y = j + dir[1];
        dfs(mat, x, y, time + 1);   
    }
}

int orangesRotting_dfs(vvi& mat)
{
    if (mat.empty()) return 0;

    int n = mat.size();
    int m = mat[0].size();

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (mat[i][j] == 2)  dfs(mat, i, j, 2);
        }
    }

    int elapsedTime = 0;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (mat[i][j] == 1) return -1;
            elapsedTime = max(elapsedTime, mat[i][j] - 2);
        }
    }
    return elapsedTime;
}

// using BFS
int orangesRotting_bfs(vvi& mat)
{
    int n = mat.size();
    int m = mat[0].size();

    const vvi directions = {{1, 0}, {0, 1}, {-1, 0}, {0, -1}};

    queue<vector<int>> q;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (mat[i][j] == 2) q.push({i, j});
        }
    }

    int elapsedTime = 0;

    while (!q.empty()) {
        elapsedTime++;

        int len = q.size();
        while (len--) {
            vector<int> cur = q.front();
            q.pop();
            int i = cur[0];
            int j = cur[1];

            for (auto dir : directions) {
                int x = i + dir[0];
                int y = j + dir[1];

                if (x >= 0 && x < n && y >= 0 && y < m && mat[x][y] == 1) {
                    mat[x][y] = 2;
                    q.push({x, y});
                }
            }
        }   
    }

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (mat[i][j] == 1) return -1;
        }
    }

    return max(0, elapsedTime-1);
}

// ---- //
int main() 
{
    vvi mat = {{2, 1, 0, 2, 1}, {1, 0, 1, 2, 1}, {1, 0, 0, 2, 1}};
    
    // cout << orangesRotting_dfs(mat) << endl;
    cout << orangesRotting_bfs(mat) << endl;
    
    return 0;
}