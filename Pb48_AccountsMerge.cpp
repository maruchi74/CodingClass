// === Accounts Merge ===
// using DFS - need to sort
// using Disjoint Set Union DSU

#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <algorithm>

using std::cout;
using std::endl;
using std::vector;
using std::string;
using std::unordered_map;
using std::unordered_set;
using vvs = vector<vector<string>>;
using std::sort;

// using DFS
void dfs(vector<string>& account, string& email, 
        unordered_set<string>& visited, 
        unordered_map<string, vector<string>>& adjacent) {

    visited.insert(email);
    account.push_back(email);

    for (string& x : adjacent[email]) {
        if (visited.find(x) == visited.end())
            dfs(account, x, visited, adjacent);
    }
}
vvs accountMerge(vvs& arr) 
{
    unordered_map<string, vector<string>> adjacent;
    unordered_set<string> visited;

    // Step 1. create a graph
    for (auto& acc : arr) {
        for (int j = 2; j < acc.size(); j++) {
            adjacent[acc[1]].push_back(acc[j]);
            adjacent[acc[j]].push_back(acc[1]);
        }
    }

    // Step 2. 인접 리스트 미리 정렬 (DFS 탐색 순서 일관성 유지)
    for (auto& [key, emails] : adjacent)
        sort(emails.begin(), emails.end()); //<-------

    vvs accounts;
    for (auto& acc: arr) {
        string accountName = acc[0];
        string firstEmail = acc[1];

        if (!visited.count(firstEmail)) {
            vector<string> merged = {accountName};
            dfs(merged, firstEmail, visited, adjacent);

            sort(merged.begin()+1, merged.end());

            accounts.push_back(merged);
        }
    }
    return accounts;
}

// using DSU
class DSU {
private:
    vector<int> parent;
    vector<int> rank; // addition for union by rank

public:
    DSU(int n) {
        parent.resize(n);
        rank.resize(n);  // addition for union by rank
        for (int i = 0; i < n; i++) parent[i] = i;
    }

    int find(int x) {
        if (parent[x] != x)
            parent[x] = find(parent[x]);
        return parent[x];
    }
    // union by rank
    void unite(int x, int y) {
        int px = find(x), py = find(y);
        if (px == py) return;

        if (rank[px] < rank[py])
            parent[px] = py;
        else if (rank[px] > rank[py])
            parent[py] = px;
        else
            parent[py] = px;
            rank[px]++;
    }
};

class Solution {
public:
    vvs accountsMerge(vvs& accounts)
    {
        unordered_map<string, int> emailToId;
        unordered_map<string, string> emailToName;
        int id = 0;

        for (auto& acc : accounts) {
            string name = acc[0];
            for (int i = 1; i < acc.size(); i++) {
                string email = acc[i];
                if (!emailToId.count(email)) {
                    emailToId[email] = id++;
                    emailToName[email] = name;
                }
            }
        }

        DSU dsu(id);

        for (auto& acc: accounts) {
            string firstEmail = acc[1];
            int firstId = emailToId[firstEmail];
            for (int i = 2; i < acc.size(); i++)
                dsu.unite(firstId, emailToId[acc[i]]);
        }

        unordered_map<int, vector<string>> rootToEmails;
        for (auto& [email, idx] : emailToId) {
            int root = dsu.find(idx);
            rootToEmails[root].push_back(email);
        }

        vvs result;
        for (auto& [root, emails] : rootToEmails) {
            sort(emails.begin(), emails.end());
            string name = emailToName[emails[0]];
            emails.insert(emails.begin(), name);
            result.push_back(emails);
        }

        return result;
    }
};

// ---- //
int main() {
    Solution sol;
    vvs accounts = {
        {"John","johnsmith@mail.com","john_newyork@mail.com"},
        {"John","johnsmith@mail.com","john00@mail.com"},
        {"Mary","mary@mail.com"},
        {"John","johnnybravo@mail.com"}
    };

    vvs res = accountMerge(accounts);
    for (vector<string>& i : res) {
        for (string& j : i) {
            cout << j << " ";
        }
        cout << endl;
    }

    // auto res = sol.accountsMerge(accounts);
    // for (auto& acc : res) {
    //     for (auto& s : acc) cout << s << " ";
    //     cout << endl;
    // }
}

