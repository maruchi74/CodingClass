// -- Flood Fill by BFS --

#include <iostream>
#include <vector>
#include <queue>

using std::cout;
using std::endl;
using std::vector;
using std::queue;
using std::pair;
using Image = std::vector<vector<int>>;
// typedef std::vector<std::vector<int>> Image;
using vpii = vector<pair<int, int>>;
using qpii = queue<pair<int, int>>;
using pii = pair<int, int>;


void bfs(Image& image, int sr, int sc, int oldColor, int newColor)
{
    vpii directions = { {1, 0}, {-1, 0}, {0, 1}, {0, -1} };
    
    // Initialize the queue for BFS
    qpii q;
    q.push({sr, sc});
    
    // Change the color of the starting pixel
    image[sr][sc] = newColor;

    // Perform BFS
    while (!q.empty()) {
        pii front = q.front();
        int x = front.first, y = front.second;
        q.pop();
        
        // Traverse all 4 directions
        for (const pii& direction : directions) 
        {
            int nx = x + direction.first;
            int ny = y + direction.second;
            
            // Check boundary conditions and color match
            if (nx >= 0 && nx < image.size() && ny >= 0 && ny < image[0].size() && 
                image[nx][ny] == oldColor) 
            {
                // Change the color and enqueue
                image[nx][ny] = newColor;
                q.push({nx, ny});
            }
        }
    }
}

Image floodFill(Image& image, int sr, int sc, int newColor)
{
    if (image.empty() || image[0].empty()) 
        return image; // Handle empty image

    if (sr < 0 || sr >= image.size() || sc < 0 || sc >= image[0].size()) {
        return image; // Handle out-of-bounds start coordinates
    }
    
    if (image[sr][sc] == newColor) return image;

    int oldColor = image[sr][sc];
    bfs(image, sr, sc, oldColor, newColor);

    return image;
}

int main()
{
    Image image = {
        {1, 1, 1, 0},
        {0, 1, 1, 1},
        {1, 0, 1, 1}
    };

    int sr = 1, sc = 2;
    int newColor = 2;

    Image result = floodFill(image, sr, sc, newColor);

    for (auto& row : result)
    {
        for (auto& pixel : row) cout << pixel << " ";
        cout << endl;
    }

    return 0;
}