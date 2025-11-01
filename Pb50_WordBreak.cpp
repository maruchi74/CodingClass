// === Word Break ===
// Using Top-Down DP - O(n^2) Time and O(n+m) Spacce
// Using Bottom Up DP - O(n*m*k) time and O(n) space
// Optimized Bottom Up DP with HashSet- O(n^2) 
// Using Trie + DFS

#include <iostream>
#include <vector>
#include <string>
#include <unordered_set>

using namespace std;

// Top-down DP
bool wordBreakRec(int ind, string& s, vector<string>& dict, vector<int>& dp)
{
    if (ind >= s.size()) return true;

    if (dp[ind] != -1) return dp[ind];

    bool possible = false;
    for (int i = 0; i < dict.size(); i++) {
        string temp = dict[i];
        if (temp.size() > s.size() - ind) continue;

        bool ok = true;
        int k = ind;
        for (int j = 0; j < temp.size(); j++) {
            if (temp[j] != s[k]) {
                ok = false;
                break;
            }
            else 
                k++;
        }
        if (ok)
            possible = wordBreakRec(ind + temp.size(), s, dict, dp);
    }
    return dp[ind] = possible;
}

bool wordBreak_TDDP(string& s, vector<string>& dict)
{
    int n = s.size();
    vector<int> dp(n+1, -1);
    string temp = "";
    return wordBreakRec(0, s, dict, dp);
}

// Bottom-up DP : O(n*m*k)
bool wordBreak_BUDP(string& s, vector<string>& dict)
{
    int n = s.size();
    vector<bool> dp(n+1, 0);
    dp[0] = 1;

    for (int i = 1; i <=n; i++) {
        for (string& w : dict) {
            int start = i - w.size();
            if (start >= 0 && dp[start] && s.substr(start, w.size()) == w) {
                dp[i] = 1;
                break;
            }
        }
    }
    return dp[n];
}

// Bottom-up DP optimized : O(n^2)
bool wordBreak_BUDP2(string& s, vector<string>& dict)
{
    unordered_set<string> wordSet(dict.begin(), dict.end());
    int n = s.size();
    vector<bool> dp(n+1, 0);
    dp[0] = 1;

    for (int i = 1; i <=n; i++) {
        for (int j = 0; j < i; j++) {
            if (dp[j] && wordSet.count(s.substr(j, i-j))) {
                dp[i] = 1;
                break;
            }
        }
    }
    return dp[n];
}

// Trie + DFS
class TrieNode {
public:
    vector<TrieNode*> children;
    bool isLeaf;

    TrieNode() : isLeaf(false), children(26, nullptr) {}
};

class Trie {    
public:
    TrieNode* root;
    Trie() {
        root = new TrieNode();
    }
    ~Trie() {
        delete root;
    }

    void insert(const string& word) {
        TrieNode* curr = root;
        for (char c : word) {
            int index = c - 'a';

            if (curr->children[index] == nullptr) {
                curr->children[index] = new TrieNode();
            }

            curr = curr->children[index];
        }
        curr->isLeaf = true;
    }
};

bool dfs(const string& s, int start, TrieNode* root, vector<int>& memo) {
    if (start == s.size()) return true;
    if (memo[start] != -1) return memo[start];

    TrieNode* node = root;
    for (int i = start; i < s.size(); i++) {
        int idx = s[i] - 'a';
        if (!node->children[idx]) break;
        node = node->children[idx];
        if (node->isLeaf && dfs(s, i+1, root, memo))
            return memo[start] = true;
    }
    return memo[start] = false;
}

bool wordBreak_Trie(string& s, vector<string>& dict) {
    Trie trie;
    for (auto& w : dict) 
        trie.insert(w);
    vector<int> memo(s.size(), -1);
    return dfs(s, 0, trie.root, memo);
}

// ---- //
int main()
{
    string s = "ilike";

    vector<string> dict = {"i", "like", "gfg"};

    cout << (wordBreak_TDDP(s, dict) ? "true" : "false") << endl;
    cout << (wordBreak_BUDP(s, dict) ? "true" : "false") << endl;
    cout << (wordBreak_BUDP2(s, dict) ? "true" : "false") << endl;
    cout << (wordBreak_Trie(s, dict) ? "true" : "false") << endl;

    return 0;
}