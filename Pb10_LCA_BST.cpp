// -- find LCA at BST by recursion or iterative --
// leetcode 235 while leetcode 236 is for binary tree

#include <iostream>

using std::cout;
using std::endl;


class Node
{
public:
    int data;
    Node* left;
    Node* right;
    Node(int x) : data(x), left(nullptr), right(nullptr) {}
};

Node* LCA_recursion(Node* root, Node* n1, Node* n2)
{
    if (root == nullptr || n1 == nullptr || n2 == nullptr) 
        return nullptr;

    if (root->data > n1->data && root->data > n2->data)
        return LCA_recursion(root->left, n1, n2);
    
    if (root->data < n1->data && root->data < n2->data)
        return LCA_recursion(root->right, n1, n2);

    return root;
}

Node* LCA_iterative(Node* root, Node* n1, Node* n2)
{
    if (root == nullptr || n1 == nullptr || n2 == nullptr) 
        return nullptr;
    
    while (root != nullptr)
    {
        if (root == n1 || root == n2) 
            return root;
        
        if (root->data > n1->data && root->data > n2->data)
            root = root->left;
        else if (root->data < n1->data && root->data < n2->data)
            root = root->right;
        else 
            return root;
    }
    return root;
}

//////////
int main() 
{
  	// Representation of input BST:
    //            20
    //           /  \
    //          8    22
    //        /   \     
    //       4    12   
    //           /   \   
    //         10    14  
    Node* root = new Node(20);
    root->left = new Node(8);
    root->right = new Node(22);
    root->left->left = new Node(4);
    root->left->right = new Node(12);
    root->left->right->left = new Node(10);
    root->left->right->right = new Node(14);

    // Node* n1 = root->left->left; // Node 4
    Node* n1 = root->left->right->left; // Node 10
    Node* n2 = root->left->right->right; // Node 14

    Node* res = LCA_recursion(root, n1, n2);
    cout << "recursion result: " << res->data << endl;

    Node* res2 = LCA_recursion(root, n1, n2);
    cout << "iterative result: " << res2->data << endl;

    return 0;
}