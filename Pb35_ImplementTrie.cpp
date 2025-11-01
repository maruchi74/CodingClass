// === Trie Data Structure ===
// insert, search, delete, and prefix

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

class TrieNode {
public:
    vector<TrieNode*> children;
    bool isLeaf;

    TrieNode() : isLeaf(false), children(26, nullptr) {}
};

class Trie {
private:
    TrieNode* root;
public:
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
    
    bool search(const string& word) {
        TrieNode* curr = root;
        for (char c : word) {
            int index = c - 'a';
            if (curr->children[index] == nullptr)
                return false;
            
            curr = curr->children[index];
        }
        return curr != nullptr && curr->isLeaf;
    }

    bool startsWith(const string& prefix) {
        TrieNode* curr = root;
        for (char c : prefix) {
            int index = c - 'a';
            if (curr->children[index] == nullptr)
                return false;

            curr = curr->children[index];
        }
        return true;
    }
};


// ---- //
int main()
{
    Trie trie;

    // 1. 단어 삽입
    trie.insert("apple");
    trie.insert("app");
    trie.insert("apply");
    trie.insert("banana");

    cout << boolalpha; // bool 값을 true/false로 출력

    // 2. 검색 (search) 테스트
    cout << "Search 'apple': " << trie.search("apple") << endl;    // true
    cout << "Search 'app': " << trie.search("app") << endl;        // true
    cout << "Search 'appl': " << trie.search("appl") << endl;      // false (단어의 끝이 아님)
    cout << "Search 'orange': " << trie.search("orange") << endl;  // false

    // 3. 접두사 검색 (startsWith) 테스트
    cout << "StartsWith 'app': " << trie.startsWith("app") << endl;  // true
    cout << "StartsWith 'appl': " << trie.startsWith("appl") << endl; // true
    cout << "StartsWith 'bana': " << trie.startsWith("bana") << endl; // true
    cout << "StartsWith 'ora': " << trie.startsWith("ora") << endl;   // false

    return 0;
}
