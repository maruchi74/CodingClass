// === Word Search === leetcode 79
// Using Backtracking + Pruning

// -- Word Search II -- leetcode 212
// Using Trie and DFS/Bracktracking ?


#include <iostream>
#include <vector>
#include <string>

using std::cout;
using std::endl;
using std::vector;
using std::string;
using vvc = vector<vector<char>>;
using std::pair;

// Backtracking + DFS
bool dfs(vvc& board, string& word, int i, int j, int index)
{
    if (i < 0 || j < 0 || i >= board.size() || j >= board[0].size() || 
        board[i][j] != word[index])
        return false;

    if (index == word.size() - 1) 
        return true;

    char temp = board[i][j];
    board[i][j] = '#';
    /*
    bool found = dfs(board, word, i+1, j, index+1) ||
                 dfs(board, word, i-1, j, index+1) ||
                 dfs(board, word, i, j+1, index+1) ||
                 dfs(board, word, i, j-1, index+1);
    */
    bool found;
    const vector<pair<int, int>> dirs = {{-1,0}, {1,0}, {0,-1}, {0,1}};
    for (const auto& dir : dirs) {
        int nr = i + dir.first;
        int nc = j + dir.second;

        if (dfs(board, word, nr, nc, index+1)) {
            found = true;
            break;
        }

    }

    board[i][j] = temp;
    return found;
}

bool exist(vvc& board, string word)
{
    int m = board.size(), n = board[0].size();

    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            if (dfs(board, word, i, j, 0))
                return true;
        }
    }
    return false;
}

// ---- //
int main()
{
    vvc board = {
                    {'A','B','C','E'},
                    {'S','F','C','S'},
                    {'A','D','E','E'}
                };
    string word = "ABCCED";

    cout << std::boolalpha;
    cout << exist(board, word); // 출력: 1 (true)

}