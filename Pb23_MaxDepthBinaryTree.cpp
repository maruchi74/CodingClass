// == Max. depth of binary tree ==
//

#include <iostream>
#include <algorithm>
#include <queue>

using std::cout;
using std::endl;
using std::max;
using std::queue;

class Node
{
public:
    int data;
    Node* left;
    Node* right;
    Node(int x) : data(x), left(nullptr), right(nullptr) {}
};

// using recursion
int height(Node* root)
{
    if (root == nullptr) return 0;

    int lHeight = height(root->left);
    int rHeight = height(root->right);

    return 1 + max(lHeight, rHeight);
}

// using level order traversal
int height2(Node* root)
{
    if (!root) return 0;

    queue<Node*> q;
    q.push(root);
    int depth = 0;

    while (!q.empty()) {
        int levelSize = q.size();

        for (int i = 0; i < levelSize; i++) {
            Node* curr = q.front();
            q.pop();
            if (curr->left) q.push(curr->left);
            if (curr->right) q.push(curr->right);
        }
        depth++;
    }
    return depth;
}

// ---- //
int main()
{
    // Constructed binary tree is
    //          5
    //        /   \
    //       8     6
    //      / \   /
    //     3   7 9
    Node* root = new Node(5);
    root->left = new Node(8);
    root->right = new Node(6);
    root->left->left = new Node(3);
    root->left->right = new Node(7);
  	root->right->left = new Node(9);

    cout << height(root) << endl;
    cout << height2(root) << endl;

    return 0;
}