// -- Validate BST --
// Using specified range of min and max - O(N), O(h)
// Using inorder traversal : O(N), O(h)
// Using Morris Traversal :  O(N), O(1) - No need of stack / recursion

#include <iostream>
#include <climits>

using std::cout;
using std::endl;

class Node
{
public:
    int data;
    Node* left;
    Node* right;

    Node(int value) : data(value), left(nullptr), right(nullptr) {}
};

// using Recursion
bool isBSTUtil(Node* node, int min, int max)
{
    if (node == nullptr) return true;

    if (node->data < min || node->data > max) return false;

    return isBSTUtil(node->left, min, node->data - 1) &&
           isBSTUtil(node->right, node->data + 1, max);
}

bool isBST(Node* root)
{
    return isBSTUtil(root, INT_MIN, INT_MAX);
}

// Using inorder traversal : O(N), O(h)
bool inorder(Node* root, int& prev)
{
    if (!root) return true;
    if (!inorder(root->left, prev)) return false;
    if (prev >= root->data) return false;

    prev = root->data;

    return inorder(root->right, prev);
}

bool isBST2(Node* root)
{
    int prev = INT_MIN;
    return inorder(root, prev);
}

// Using Morris Traversal :  O(N), O(1)
// using the fact that in-order traversal is strictly increading
bool isBST3(Node* root)
{
    Node* curr = root;
    Node* pre = nullptr;
    int prevValue = INT_MIN;

    while (curr != nullptr)
    {
        if (curr->left == nullptr)
        {
            if (curr->data <= prevValue) return false;

            prevValue = curr->data;
            curr = curr->right;
        }
        else
        {
            pre = curr->left;
            while (pre->right != nullptr && pre->right != curr)
            {
                pre = pre->right;
            }
            if (pre->right == nullptr)
            {
                pre->right = curr;
                curr = curr->left;
            }
            else
            {
                pre->right = nullptr;
                if (curr->data <= prevValue) return false;

                prevValue = curr->data;
                curr = curr->right;
            }
        }

    }
    return true;
}


int main()
{
    // Create a sample binary tree
    //     10
    //    /  \
    //   5    20
    //        / \
    //       9   25

    Node* root = new Node(10);
    root->left = new Node(5);
    root->right = new Node(20);
    root->right->left = new Node(9);
    root->right->right = new Node(25);

    if (isBST(root)) cout << "True" << endl;
    else cout << "False" << endl;

    if (isBST2(root)) cout << "True" << endl;
    else cout << "False" << endl;

    if (isBST3(root)) cout << "True" << endl;
    else cout << "False" << endl;

    return 0;
}
