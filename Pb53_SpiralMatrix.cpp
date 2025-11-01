// -- Spiral Matrix --
// Using Simulation by Visited Matrix - O(m*n) Time and O(m*n) Space
// Using Boundary Traversal - O(m*n) Time and O(1) Space

// #include <bits/stdc++.h>
// using namespace std;

#include <iostream>
#include <vector>

using std::cout;
using std::endl;
using std::vector;
using vvi = vector<vector<int>>;
using vvb = vector<vector<bool>>;

// Using Simulation by Visited Matrix
vector<int> spirallyTraverse(vvi& mat)
{
    int m = mat.size();
    int n = mat[0].size();
    vector<int> res;
    vvb vis(m, vector<bool>(n, false));

    // Change in row index for each direction
    vector<int> dr = {0, 1, 0, -1};
    // Change in column index for each direction
    vector<int> dc = {1, 0, -1, 0};

    int r = 0, c = 0;
    int idx = 0;

    for (int i = 0; i < m*n; i++)
    {
        res.push_back(mat[r][c]);
        vis[r][c] = true;

        int newR = r + dr[idx];
        int newC = c + dc[idx];

        if ( 0 <= newR && newR < m && 0 <= newC && newC < n &&
             !vis[newR][newC] )
        {
            r = newR;
            c = newC;
        }
        else
        {
            idx = (idx + 1) % 4;
            r += dr[idx];
            c += dc[idx];
        }
    }

    return res;
}

// Using Boundary Traversal
vector<int> spirallyTraverse2(vvi& mat)
{
    vector<int> res;
    int top = 0;
    int bottom = mat.size() - 1;
    int left = 0;
    int right = mat[0].size() - 1;

    while (top <= bottom && left <= right)
    {
        for (int i = left; i <= right; i++)
            res.push_back(mat[top][i]);  // left -> right
        top++;

        for (int i = top; i <= bottom; i++)
            res.push_back(mat[i][right]); // top -> bottom
        right--;

        if (top <= bottom) // right -> left
        {
            for (int i = right; i >= left; i--)
                res.push_back(mat[bottom][i]);
            bottom--;
        }

        if (left <= right) // bottom -> top
        {
            for (int i = bottom; i >= top; i--)
                res.push_back(mat[i][left]);
            left++;
        }
    }
    
    return res;
}


int main() 
{
    // vvi mat = { { 1,  2,  3,  4 },
    //             { 5,  6,  7,  8 },
    //             { 9,  10, 11, 12 },
    //             { 13, 14, 15, 16 } 
    //           };
    vvi mat = { { 1,  2,  3,  4 },
                { 5,  6,  7,  8 },
                { 9,  10, 11, 12 },
                { 13, 14, 15, 16 },
                { 17, 18, 19, 20 }  
              };

    // vector<int> res = spirallyTraverse(mat);
    vector<int> res = spirallyTraverse2(mat);

    for (int num : res) 
    {
        cout << num << " ";
    }
    return 0;
}


