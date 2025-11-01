// == Lowest Common Ancestor (LCA) in a Binary Tree ==
// -- leetcode 236 while leetcode 235 is for BST
// Recursion using Single Traversal - O(n) Time and O(h) Space
// Using Arrays to Store Paths of Nodes from Root - O(n) Time and O(n) Space


#include <iostream>
#include <vector>
#include <algorithm>

using std::cout;
using std::endl;
using std::vector;
using std::min;

class Node
{
public:
    int data;
    Node *left, *right;
    Node(int x) : data(x), left(nullptr), right(nullptr) {}
};

// single traversal - recursion : O(n) Time and O(h) Space
Node* lca1(Node* root, int n1, int n2)
{
    if (!root) return nullptr;

    if (root->data == n1 || root->data == n2) 
        return root;
    
    Node* leftLca = lca1(root->left, n1, n2);
    Node* rightLca = lca1(root->right, n1, n2);

    if (leftLca && rightLca) return root;

    return leftLca ? leftLca : rightLca;
}

// 
bool findPath(Node* root, vector<Node*>& path, int k)
{
    if (root == nullptr) return false;

    path.push_back(root);

    if (root->data == k || 
        findPath(root->left, path, k) ||
        findPath(root->right, path, k))
        return true;

    path.pop_back();

    return false;
}
// 
Node* lca2(Node* root, int n1, int n2)
{
    vector<Node*> path1, path2;
    if (!findPath(root, path1, n1) || !findPath(root, path2, n2))
        return nullptr;
    
    Node* lca_node = nullptr;
    size_t min_len = min(path1.size(), path2.size());

    for (size_t i = 0; i < min_len; i++) {
        if (path1[i] == path2[i]) 
            lca_node = path1[i];
        else 
            break;
    }
    return lca_node;
}


// ---- //
int main()
{
    // construct the binary tree
  	//			   1
    //           /   \
    //          2     3
    //         / \   / \
    //        4  5  6   7 
    //             /
    //            8
    Node* root = new Node(1);
    root->left = new Node(2);
    root->right = new Node(3);
    root->left->left = new Node(4);
    root->left->right = new Node(5);
    root->right->left = new Node(6);
    root->right->right = new Node(7);
    root->right->left->left = new Node(8);

    // Node* ans = lca1(root, 6, 7);
    Node* ans = lca2(root, 8, 7);

  	if(ans == nullptr)
      	cout << "No common ancestor found";
	else
      	cout << ans->data;

    return 0;
}
