// Threaded Binary Tree
// without stack and recursion

#include <iostream>

using std::cout;
using std::endl;

// typedef struct Node
// {
// int data;
// Node* left;
// Node* right;
// bool rightThread;
// } Node;

class Node
{
public:
    int data;
    Node* left;
    Node* right;
    bool rightThread;
    Node(int val) : data(val), left(nullptr), right(nullptr), rightThread(false) {}

};

Node* leftMost(Node* n)
{
    if (n == nullptr) return nullptr;
    while (n->left != nullptr)
        n = n->left;

    return n;
}

void inOrder(Node* root)
{
    Node* cur = leftMost(root);
    while (cur != nullptr)
    {
        cout << cur->data << " ";
        if (cur->rightThread) cur = cur->right;
        else cur = leftMost(cur->right);
    }
}

