// === Numbers of Islands ===
// 1. using DFS and additional matrix : O(N*M), O(N*M) <------
// 2. using space-optimized DFS : O(N*M), O(1)
// 3. using BFS : O(N*M), O(N*M) <-------------
// 4. using space-optimized BFS : O(N*M), O(N+M)
// 5. using Disjoint set : O(N*M), O(N*M) ???

#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include <numeric>

using std::cout;
using std::endl;
using std::vector;
using std::queue;
using std::pair;

using vvc = vector<vector<char>>;
using vvb = vector<vector<bool>>;

// 1. DFS without modifying the original grid matrix
void dfs(vvc& grid, int r, int c, vvb& visited)
{ 
    int R = grid.size(), C = grid[0].size();
    if (r < 0 || c < 0 || r >= R || c >= C || grid[r][c] != 'L' || visited[r][c])
        return;

    visited[r][c] = true;

    dfs(grid, r+1, c, visited);
    dfs(grid, r-1, c, visited);
    dfs(grid, r, c+1, visited);
    dfs(grid, r, c-1, visited);
}
int countIslands_dfs(vvc& grid)
{
    if (grid.empty()) return 0;

    int R = grid.size(), C = grid[0].size();
    vvb visited(R, vector<bool>(C, false));

    int count = 0;
    for (int r = 0; r < R; r++) {
        for (int c = 0; c < C; c++) {
            if (grid[r][c] == 'L' && !visited[r][c]) {
                count++;
                dfs(grid, r, c, visited);
            }
        }
    }
    return count;
}

// 2. DFS space-optimized by modifying the original grid matrix
void dfs_so(vvc& grid, int r, int c)
{
    int R = grid.size(), C = grid[0].size();
    if (r < 0 || c < 0 || r >= R || c >= C || grid[r][c] != 'L')
        return;

    grid[r][c] = 'W';

    dfs_so(grid, r+1, c);
    dfs_so(grid, r-1, c);
    dfs_so(grid, r, c+1);
    dfs_so(grid, r, c-1);
}


// 3. BFS, no overhead of recursion
void bfs(vvc& grid, int r, int c, vvb& visited)
{
    int R = grid.size(), C = grid[0].size();
    const vector<pair<int, int>> dirs = {{-1,0}, {1,0}, {0,-1}, {0,1}};

    queue<pair<int, int>> q;
    q.push({r, c});
    visited[r][c] = true;

    while (!q.empty()) {
        pair<int, int> curr = q.front();
        q.pop();
        int r = curr.first;
        int c = curr.second;

        for (const auto& dir : dirs) {
            int dr = dir.first;
            int dc = dir.second;
            int nr = r + dr;
            int nc = c + dc;

            if (nr >= 0 && nr < R && nc >= 0 && nc < C &&
                grid[nr][nc] == 'L' && !visited[nr][nc]) {
                    visited[nr][nc] = true;
                    q.push({nr, nc});
            }
        }
    }
}
int countIslands_bfs(vvc& grid)
{
    if (grid.empty()) return 0;

    int R = grid.size(), C = grid[0].size();
    vvb visited(R, vector<bool>(C, false));

    int count = 0;
    for (int r = 0; r < R; r++) {
        for (int c = 0; c < C; c++) {
            if (grid[r][c] == 'L' && !visited[r][c]) {
                count++;
                bfs(grid, r, c, visited);
            }
        }
    }
    return count;
}

// 4. BFS, space optimized  O(N*M), O(N + M) by modifying the grid
void bfs_so(vvc& grid, int r, int c)
{
    int R = grid.size(), C = grid[0].size();
    const vector<pair<int, int>> dirs = {{-1,0}, {1,0}, {0,-1}, {0,1}};

    queue<pair<int, int>> q;
    q.push({r, c});

    while (!q.empty()) {
        pair<int, int> curr = q.front();
        q.pop();
        int r = curr.first;
        int c = curr.second;

        grid[r][c] = 'W';

        for (const auto& dir : dirs) {
            int dr = dir.first;
            int dc = dir.second;
            int nr = r + dr;
            int nc = c + dc;

            if (nr >= 0 && nr < R && nc >= 0 && nc < C &&
                grid[nr][nc] == 'L') {
                    grid[nr][nc] = 'W';
                    q.push({nr, nc});
            }
        }
    }
}

int countIslands_bfs_so(vvc& grid)
{
    if (grid.empty()) return 0;

    int R = grid.size(), C = grid[0].size();
    int count = 0;

    for (int r = 0; r < R; r++) {
        for (int c = 0; c < C; c++) {
            if (grid[r][c] == 'L') {
                count++;
                bfs_so(grid, r, c);
            }
        }
    }
    return count;
}


// using Disjoint Set
class SolutionDSU {
private:
    vector<int> parent;
    vector<int> size;
    int count = 0;

    int find(int i) {
        if (parent[i] == i) return i;
        return parent[i] = find(parent[i]);
    }
    void unite(int i, int j) {
        int rootI = find(i);
        int rootJ = find(j);
        if (rootI == rootJ) return;

        if (size[rootI] < size[rootJ]) std::swap(rootI, rootJ);
        parent[rootJ] = rootI;
        size[rootI] += size[rootJ];
        count--;
    }

public:
    int countIslands_dsu(vvc& grid) {
        if (grid.empty() || grid[0].empty()) return 0;

        int R = grid.size();
        int C = grid[0].size();
        int total = R * C;

        parent.resize(total);
        std::iota(parent.begin(), parent.end(), 0);
        size.assign(total, 1);
        count = 0;

        for (int i = 0; i < R; i++) {
            for (int j = 0; j < C; j++) {
                if (grid[i][j] == 'L')
                    count++;
            }
        }

        // vector<pair<int, int>> dirs = {{1,0}, {-1,0}, {0,1}, {0, -1}}; // 
        vector<pair<int, int>> dirs = {{1,0}, {0,1}}; // 
        for (int r = 0; r < R; r++) {
            for (int c = 0; c < C; c++) {
                if (grid[r][c] == 'W') continue;

                int currIdx = r * C + c;

                for (const auto& [dr, dc] : dirs) {
                    int nr = r + dr;
                    int nc = c + dc;

                    if (nr >= 0 && nr < R && nc >= 0 && nc < C && grid[nr][nc] == 'L') {
                        int neighborIdx = nr * C + nc;
                        unite(currIdx, neighborIdx);
                    }
                }
            }
        }
        return count;
    }
};


// ---- //
int main()
{
// Updated grid with 'L' for land and 'W' for water
vvc grid = { { 'L', 'W', 'W', 'W', 'W' },
             { 'W', 'L', 'W', 'W', 'L' },
             { 'L', 'W', 'W', 'L', 'L' },
             { 'W', 'W', 'W', 'W', 'W' },
             { 'L', 'W', 'L', 'L', 'W' } };

// -- DFS --
cout << countIslands_dfs(grid) << endl;
// cout << countIslands_dfs_so(grid) << endl; // will modify the original grid

// -- BFS --
// cout << countIslands_bfs(grid) << endl;
// cout << countIslands_bfs_so(grid) << endl; // modify the original grid

// -- DSU --
// SolutionDSU dsu;
// cout << dsu.countIslands_dsu(grid) << endl;


return 0;  
}