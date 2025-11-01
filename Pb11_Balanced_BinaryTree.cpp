// == Balanced binary tree check ==
// Using Single Traversal - O(n) Time and O(h) Space

#include <iostream>
#include <cmath> // for abs
#include <algorithm> //for max

using std::cout;
using std::endl;
using std::max;

class Node
{
public:
    int data;
    Node* left;
    Node* right;
    Node(int x) : data(x), left(nullptr), right(nullptr) {}
};

int isBalancedRec(Node* root)
{
    if (root == nullptr) return 0;

    int lHeight = isBalancedRec(root->left);
    int rHeight = isBalancedRec(root->right);

    if (lHeight == -1 || rHeight == -1 || abs(lHeight - rHeight) > 1)
        return -1;

    return max(lHeight, rHeight) + 1;
}

bool isBalanced(Node* root)
{
    return (isBalancedRec(root) > 0);
}

void deleteTree(Node* root) {
    if (!root) return;
    deleteTree(root->left);
    deleteTree(root->right);
    delete root;
}

// ---- //
int main()
{
    Node* root = new Node(1);
    root->left = new Node(2);
    root->right = new Node(3);
    root->left->left = new Node(4);
    root->left->right = new Node(5);
    root->left->left->left = new Node(8);

    cout << (isBalanced(root) ? "True" : "False");

    deleteTree(root);

    return 0;
}