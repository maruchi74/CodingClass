// === Binary Matrix ===
//
// Using BFS - O(n*m), O(n*m)
// Using BFS and optimization - O(n*m), O(1)

#include <iostream>
#include <vector>
#include <queue>
#include <climits>

using std::cout;
using std::endl;
using std::vector;
using std::queue;
using std::pair;

using vi = vector<int>;
using vvi = vector<vector<int>>;
using vpii = vector<pair<int, int>>;

// BFS without modifying the original
vvi updateMatrix0(const vvi& mat)
{
    int m = mat.size(), n = mat[0].size();
    vvi dist(m, vi(n, INT_MAX));
    queue<pair<int, int>> q;

    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            if (mat[i][j] == 0) {
                dist[i][j] = 0;
                q.push({i, j});
            }      
        }
    }
    
    vector<pair<int, int>> dirs = {{0,1}, {1,0}, {0,-1}, {-1,0}};

    while (!q.empty()) {
        auto [x, y] = q.front(); q.pop();
        int cur_dist = dist[x][y];

        for (auto [dx, dy] : dirs) {
            int nx = x + dx, ny = y + dy;
            if (nx < 0 || ny < 0 || nx >= m || ny >= n) 
                continue;
            
            int new_dist = cur_dist + 1;

            if (dist[nx][ny] > new_dist) {
                dist[nx][ny] = new_dist;
                q.push({nx, ny});
            }            
        }
    }
    
    return dist;
}

// BFS in place
vvi updateMatrix(vvi& mat)
{
    int m = mat.size(), n = mat[0].size();
    queue<pair<int, int>> q;

    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            if (mat[i][j] == 0) 
                q.push({i, j});
            else 
                mat[i][j] = INT_MAX;
        }
    }

    vector<pair<int, int>> dirs = {{0,1}, {1,0}, {0,-1}, {-1,0}};

    while (!q.empty()) {
        auto [x, y] = q.front(); q.pop();
        int cur_dist = mat[x][y];

        for (auto [dx, dy] : dirs) {
            int nx = x + dx, ny = y + dy;
            if (nx < 0 || ny < 0 || nx >= m || ny >= n) 
                continue;
            
            int new_dist = cur_dist + 1;

            if (mat[nx][ny] > new_dist) {
                mat[nx][ny] = new_dist;
                q.push({nx, ny});
            }        
        }
    }

    return mat;
}


// --------- helper functions -------
void displayMatrix(const vector<vector<int>>& mat) {
    for (const auto& row : mat) {
        for (int val : row) {
            cout << val << " ";
        }
        cout << endl;
    }
    cout << "------------" << endl;
}

// ---- //
int main()
{
    vvi mat = { {0, 1, 1, 1}, 
                {1, 1, 1, 0}, 
                {0, 1, 0, 1}
    };
    // vvi mat = {
    //     {0, 0, 0},
    //     {0, 1, 1},
    //     {1, 1, 1}
    // };
    cout << "Original matrix: " << endl;
    displayMatrix(mat);

    // vvi res = updateMatrix0(mat);
    vvi res = updateMatrix(mat);

    cout << "Distance matrix: " << endl;
    displayMatrix(res);

    return 0;
}