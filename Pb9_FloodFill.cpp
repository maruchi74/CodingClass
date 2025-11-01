// ===  Flood Fill ===
// using DFS by recursion
// using DFS by stack instead of recursion
// using BFS

#include <iostream>
#include <vector>
#include <stack>
#include <queue>

using std::cout;
using std::endl;
using std::vector;
using std::stack;
using std::queue;
using std::pair;
using vvi = vector<vector<int>>;
using pii = pair<int, int>;

// using DFS
void dfs(vvi& image, int x, int y, int oldColor, int newColor)
{
    if ( x < 0 || x >= image.size() || y < 0 || y >= image[0].size() )
        return;
    if ( image[x][y] != oldColor )
        return;

    image[x][y] = newColor;
    // 4-directions
    dfs(image, x+1, y, oldColor, newColor);
    dfs(image, x-1, y, oldColor, newColor);
    dfs(image, x, y+1, oldColor, newColor);
    dfs(image, x, y-1, oldColor, newColor);
}

vvi floodFill_dfs(vvi& image, int sr, int sc, int newColor)
{
    if (image[sr][sc] == newColor) return image;

    int oldColor = image[sr][sc];
    dfs(image, sr, sc, oldColor, newColor);

    return image;
}

// DFS by Stack instead of recursion
vvi floodFill_stack(vvi& image, int sr, int sc, int newColor)
{
    int oldColor = image[sr][sc];
    if (oldColor == newColor) return image;

    int m = image.size(), n = image[0].size();
    stack<pair<int, int>> st;
    st.push({sr, sc});

    while (!st.empty()) {
        auto [r, c] = st.top(); st.pop();

        if (r < 0 || r >= m || c < 0 || c >= n) continue;
        if (image[r][c] != oldColor) continue;
                
        image[r][c] = newColor;

        st.push({r+1, c});
        st.push({r-1, c});
        st.push({r, c+1});
        st.push({r, c-1});
    }
    return image;
}

// using BFS
vvi floodFill_bfs(vvi& image, int sr, int sc, int newColor)
{
    int oldColor = image[sr][sc];
    if (oldColor == newColor) return image;

    int m = image.size(), n = image[0].size();
    queue<pair<int, int>> q;
    q.push({sr, sc});
    image[sr][sc] = newColor;

    vector<pair<int,int>> dirs = {{1,0}, {-1,0}, {0,1}, {0,-1}};

    while (!q.empty()) {
        auto [r, c] = q.front(); q.pop();

        for (auto [dr, dc] : dirs) {
            int nr = r + dr, nc = c + dc;
            if (nr >= 0 && nr < m && nc >= 0 && nc < n && image[nr][nc] == oldColor) {
                image[nr][nc] = newColor;
                q.push({nr, nc});
            }
        }
    }

    return image;
}


// ---- //
int main()
{
    vvi image = {
        {1, 1, 1, 0},
        {0, 1, 1, 1},
        {1, 0, 1, 1}
    };

    int sr = 1, sc = 2;
    int newColor = 2;

    // vvi result = floodFill_dfs(image, sr, sc, newColor);
    vvi result = floodFill_stack(image, sr, sc, newColor);
    // vvi result = floodFill_bfs(image, sr, sc, newColor);

    for (auto& row : result) {
        for (auto& pixel : row) cout << pixel << " ";
        cout << endl;
    }


    return 0;
}