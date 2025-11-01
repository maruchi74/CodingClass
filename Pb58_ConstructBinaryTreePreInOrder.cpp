// === Construct Tree from given Inorder and Preorder traversals ==
// Using Pre-order traversal and Hash map 
// without class - O(n) Time and O(n) Space 
// with class - O(n) Time and O(n) Space 

#include <iostream>
#include <vector>
#include <queue>
#include <unordered_map>

using std::cout;
using std::endl;
using std::vector;
using std::queue;
using std::unordered_map;
using vi = vector<int>;
using uo_map_ii = unordered_map<int, int>;

class Node
{
public:
    int data;
    Node *left, *right;
    Node(int x) : data(x), left(nullptr), right(nullptr) {}
};

// Using Pre-order traversal and Hash map
Node* buildTreeRecur(unordered_map<int, int>& mp, vi& preorder, int& preIndex, 
                     int left, int right)
{
    if (left > right) return nullptr;

    int rootVal = preorder[preIndex];
    preIndex++;

    Node* root = new Node(rootVal);

    int index = mp[rootVal];

    root->left = buildTreeRecur(mp, preorder, preIndex, left, index-1);
    root->right = buildTreeRecur(mp, preorder, preIndex, index+1, right);    

    return root;
}

Node* buildTree1(vi& inorder, vi& preorder)
{
    unordered_map<int, int> mp;
    for (int i = 0; i < inorder.size(); i++)
        mp[inorder[i]] = i;

    int preIndex = 0;
    Node* root = buildTreeRecur(mp, preorder, preIndex, 0, inorder.size()-1);

    return root;
}

class SolutionBuildTree
{
public:
    unordered_map<int, int> inorderIdx;
    int preorderIdx = 0;

    Node* buildTree(vector<int>& inorder, vector<int>& preorder) 
    {
        for (int i = 0; i < inorder.size(); i++)
            inorderIdx[inorder[i]] = i;

        return build(preorder, 0, inorder.size()-1);
    }
private:
    Node* build(vector<int>& preorder, int inLeft, int inRight)
    {
        if (inLeft > inRight) return nullptr;

        int rootVal = preorder[preorderIdx++];
        Node* root = new Node(rootVal);

        int idx = inorderIdx[rootVal];

        root->left = build(preorder, inLeft, idx-1);
        root->right = build(preorder, idx+1, inRight);

        return root;
    }
};

// ----- helper function ----------
void printLevelOrder(Node* root)
{
    if (root == nullptr) {
        cout << "[] ";
        return;
    }
    queue<Node*> q;
    q.push(root);
    
    cout << "Levelorder: [";

    while (!q.empty())
    {
        Node* curr = q.front();
        q.pop();

        cout << curr->data;

        if (curr->left != nullptr) q.push(curr->left);
        if (curr->right != nullptr) q.push(curr->right);

        if (!q.empty()) cout << ", ";
    }
    cout << "]" << endl;
}

void deleteTree(Node* node) {
    if (node == nullptr) return;
    deleteTree(node->left);
    deleteTree(node->right);
    delete node;
}

// ---- //
int main() 
{
    // vector<int> inorder = {3, 1, 4, 0, 5, 2};
    // vector<int> preorder = {0, 1, 3, 4, 2, 5};
    //      3
    //     / \
    //    9   20
    //       /  \
    //      15   7
    vector<int> inorder = {9, 3, 15, 20, 7};
    vector<int> preorder = {3, 9, 20, 15, 7};

    // Node* root = buildTree1(inorder, preorder);

    SolutionBuildTree sol;
    Node* root = sol.buildTree(inorder, preorder);

    printLevelOrder(root);

    return 0;
}