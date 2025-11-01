// === Minimum Height Trees ===
// using BFS/Leaf Trimming

#include <iostream>
#include <vector>
#include <queue>

using std::cout;
using std::endl;
using std::vector;
using std::queue;
using vi = vector<int>;
using vvi = vector<vector<int>>;


// using BFS/Leaf Trimming
vector<int> findMinHeightTrees(int n, vvi& edges) {
    if (n == 1) return {0};
    if (n == 0) return {};

    // 1. Build the adjacency list and degree array
    vector<vector<int>> adj(n);
    vector<int> degree(n, 0);

    for (const auto& edge : edges) {
        adj[edge[0]].push_back(edge[1]);
        adj[edge[1]].push_back(edge[0]);
        degree[edge[0]]++;
        degree[edge[1]]++;
    }

    // 2. Find initial leaves (nodes with degree 1)
    queue<int> leaves;
    for (int i = 0; i < n; ++i) {
        if (degree[i] == 1) 
            leaves.push(i);
    }

    // 3. Iterative trimming
    int remaining_nodes = n;
    while (remaining_nodes > 2) {
        int num_leaves_in_layer = leaves.size();
        remaining_nodes -= num_leaves_in_layer;

        for (int i = 0; i < num_leaves_in_layer; i++) {
            int leaf = leaves.front();
            leaves.pop();

            // Get the neighbor of the current leaf
            for (int neighbor : adj[leaf]) {
                degree[neighbor]--;
                if (degree[neighbor] == 1) 
                    leaves.push(neighbor);
            }
        }
    }

    // 4. Collect the final remaining nodes
    vector<int> result;
    while (!leaves.empty()) {
        result.push_back(leaves.front());
        leaves.pop();
    }

    return result;
}

// ---- //
int main() 
{
    // Example 1
    int n1 = 4;
    vvi edges1 = {{1,0},{1,2},{1,3}};
    vi result1 = findMinHeightTrees(n1, edges1);
    std::cout << "Example 1 Output: ";
    for (int root : result1) {
        std::cout << root << " ";
    }
    std::cout << std::endl; // Expected: 1

    // Example 2
    int n2 = 6;
    vvi edges2 = {{3,0},{3,1},{3,2},{3,4},{5,4}};
    vi result2 = findMinHeightTrees(n2, edges2);
    std::cout << "Example 2 Output: ";
    for (int root : result2) {
        std::cout << root << " ";
    }
    std::cout << std::endl; // Expected: 3 4

    return 0;
}