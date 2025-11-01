// == binary tree level order traversal ==
// using recursion - O(n) time and O(n) space
// using queue - O(n) time and O(n) space

#include <iostream>
#include <queue>

using std::cout;
using std::endl;
using std::vector;
using std::queue;
using vvi = vector<vector<int>>;

class Node
{
public:
    int data;
    Node *left, *right;
    Node(int value) : data(value), left(nullptr), right(nullptr) {}
};

// using recursion
void levelOrderRec(Node* root, int level, vvi& res)
{
    if (root == nullptr) return;
    if (res.size() <= level) res.push_back({});

    res[level].push_back(root->data);

    levelOrderRec(root->left, level + 1, res);
    levelOrderRec(root->right, level + 1, res);
}
vvi levelOrder(Node* root)
{
    vvi res;
    levelOrderRec(root, 0, res);
    return res;
}

// using Queue
vvi levelOrder_Queue(Node* root)
{
    if (root == nullptr) return {};

    queue<Node*> q;
    vvi res;

    q.push(root);
    int currLevel = 0;

    while (!q.empty()) {
        int len = q.size();
        res.push_back({});

        for (int i = 0; i < len; i++) {
            Node* node = q.front();
            q.pop();

            res[currLevel].push_back(node->data);

            if (node->left != nullptr) q.push(node->left);
            if (node->right != nullptr) q.push(node->right);
        }
        currLevel++;
    }

    return res;
}


int main() {
    //         5
    //        /  \
    //      12    13
    //     /  \     \
    //    7     14    2
    //   / \   /  \  / \
    // 17  23 27  3  8  11

    Node* root = new Node(5);
    root->left = new Node(12);
    root->right = new Node(13);

    root->left->left = new Node(7);
    root->left->right = new Node(14);

    root->right->right = new Node(2);

    root->left->left->left = new Node(17);
    root->left->left->right = new Node(23);

    root->left->right->left = new Node(27);
    root->left->right->right = new Node(3);

    root->right->right->left = new Node(8);
    root->right->right->right = new Node(11);

    // vvi res = levelOrder(root);
    vvi res = levelOrder_Queue(root);

    cout << "[ ";
    for (vector<int> level : res) {
        cout << "[";
        for (int i = 0; i < level.size(); i++) {
            cout << level[i];
            if (i < level.size() - 1) cout << ", ";
        }
        cout << "] ";
    }
    cout << " ]" << endl;

    return 0;
}