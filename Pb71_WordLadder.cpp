// === Word Ladder ===
// using Bi-directional BFS

#include <iostream>
#include <unordered_set>
#include <queue>
#include <string>
#include <vector>

using namespace std;

// using bi-directional BFS
int ladderLength(string& beginWord, string& endWord, vector<string>& wordList) 
{
    unordered_set<string> wordSet(wordList.begin(), wordList.end());
    if (!wordSet.count(endWord)) return 0;

    unordered_set<string> beginSet{beginWord};
    unordered_set<string> endSet{endWord};

    int len = 1;

    while (!beginSet.empty() && !endSet.empty()) {
        if (beginSet.size() > endSet.size()) swap(beginSet, endSet);

        unordered_set<string> nextLevel;

        for (const string& word : beginSet) {
            for (int i = 0; i < word.size(); i++) {
                string temp = word;

                for (char c = 'a'; c <= 'z'; c++) {
                    temp[i] = c;

                    if (endSet.count(temp)) 
                        return len + 1;
                    if (wordSet.count(temp)) {
                        nextLevel.insert(temp);
                        wordSet.erase(temp);
                    }
                }
            }    
        }
        beginSet = nextLevel;
        len++;
    }
    return 0;
}

// ---- //
int main() 
{
    vector<string> wordList = {"hot","dot","dog","lot","log","cog"};
    string beginWord = "hit";
    string endWord = "cog";
    cout << ladderLength(beginWord, endWord, wordList) << endl; // 출력: 5


    return 0;
}