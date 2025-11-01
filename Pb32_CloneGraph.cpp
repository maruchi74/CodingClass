// === Clone Graph ===
// -- Deep copy
// DFS
// BFS

#include <iostream>
#include <vector>
#include <unordered_map>
#include <queue>
#include <unordered_set>

using std::cout;
using std::endl;
using std::vector;
using std::unordered_map;
using std::queue;
using std::unordered_set;

class Node {
public:
    int val;
    vector<Node*> neighbors;
    Node() : val(0), neighbors(vector<Node*>()) {}
    Node(int x) : val(x), neighbors(vector<Node*>()) {}
    Node(int x, vector<Node*> neigh) : val(x), neighbors(neigh) {}
};

// DFS
unordered_map<Node*, Node*> vis;

Node* dfs(Node* node)
{
    if (vis.count(node)) return vis[node];

    Node* clone = new Node(node->val);
    vis[node] = clone;

    for (Node* neigh : node->neighbors)
        clone->neighbors.push_back(dfs(neigh));

    return clone;
}

Node* cloneGraph_dfs(Node* node)
{
    if (!node) return nullptr;

    return dfs(node);
}

// BFS
Node* cloneGraph_bfs(Node* node)
{
    if (!node) return nullptr;

    unordered_map<Node*, Node*> vis;
    queue<Node*> q;

    Node* clone = new Node(node->val);
    vis[node] = clone;
    q.push(node);

    while (!q.empty()) {
        Node* curr = q.front(); q.pop();

        for (Node* neigh : curr->neighbors) {
            if (vis.find(neigh) == vis.end()) {
                vis[neigh] = new Node(neigh->val);
                q.push(neigh);
            }
            vis[curr]->neighbors.push_back(vis[neigh]);
        }
    }
    return clone;
}


//

// ------ Helper functions -------
void printGraph(Node* node) {
    unordered_set<Node*> visited;
    queue<Node*> q;
    q.push(node);
    visited.insert(node);

    while (!q.empty()) {
        Node* cur = q.front(); q.pop();
        cout << "Node " << cur->val << " -> ";

        for (Node* neighbor : cur->neighbors) {
            cout << neighbor->val << " ";
            if (visited.find(neighbor) == visited.end()) {
                visited.insert(neighbor);
                q.push(neighbor);
            }
        }
        cout << endl;
    }
}

// ---- //
int main() 
{
    // 그래프:   1--2
    //         |  |
    //         4--3
    Node* node1 = new Node(1);
    Node* node2 = new Node(2);
    Node* node3 = new Node(3);
    Node* node4 = new Node(4);

    node1->neighbors = {node2, node4};
    node2->neighbors = {node1, node3};
    node3->neighbors = {node2, node4};
    node4->neighbors = {node1, node3};

    cout << "Original Graph:" << endl;
    printGraph(node1);

    Node* cloned = cloneGraph_dfs(node1);
    // Node* cloned = cloneGraph_bfs(node1);

    cout << "\nCloned Graph:" << endl;
    printGraph(cloned);
    
    return 0;
}