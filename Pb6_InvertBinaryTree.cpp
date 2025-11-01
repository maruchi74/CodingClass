// == Invert Binary Tree ==
// by recursion 
// by iteration

#include <iostream>
#include <queue>
#include <algorithm>

using std::cout;
using std::endl;
using std::queue;
using std::swap;

class TreeNode
{
public:
    int data;
    TreeNode* left;
    TreeNode* right;
    TreeNode(int x) : data(x), left(nullptr), right(nullptr) {}
};

TreeNode* invertTree_rec(TreeNode* root)
{
    if (root == nullptr) return nullptr;

    TreeNode* left = invertTree_rec(root->left);
    TreeNode* right = invertTree_rec(root->right);

    root->left = right;
    root->right = left;

    return root;
}

TreeNode* invertTree_iter(TreeNode* root)
{
    if (root == nullptr) return nullptr;

    queue<TreeNode*> q;
    q.push(root);

    while (!q.empty()) {
        TreeNode* curr = q.front();
        q.pop();

        swap(curr->left, curr->right);

        if (curr->left != nullptr) q.push(curr->left);
        if (curr->right != nullptr) q.push(curr->right);
    }

    return root;
}

// helper functions
void deleteTree(TreeNode* root)
{
    if (!root) return;
    deleteTree(root->left);
    deleteTree(root->right);
    delete root;

}

// Level Order 출력 (개선된 버전)
void levelOrderPrint(TreeNode* root) {
    if (!root) {
        cout << "Empty tree" << endl;
        return;
    }
    
    queue<TreeNode*> q;
    q.push(root);
    
    while (!q.empty()) {
        TreeNode* curr = q.front();
        q.pop(); 
        cout << curr->data << " ";
        
        // null이 아닌 자식만 큐에 추가
        if (curr->left) q.push(curr->left);
        if (curr->right) q.push(curr->right);
    }
    cout << endl;
}

// ---- //
int main()
{
    // Input Tree:
    //       1
    //      / \
    //     2   3
    //    / \
    //   4   5
    TreeNode* root = new TreeNode(1);
    root->left = new TreeNode(2);
    root->right = new TreeNode(3);
    root->left->left = new TreeNode(4);
    root->left->right = new TreeNode(5);

    cout << "Original: ";
    levelOrderPrint(root);

    // TreeNode* res1 = invertTree_rec(root);
    // cout << "Recursion result: ";
    // levelOrderPrint(res1);

    TreeNode* res2 = invertTree_iter(root);
    cout << "Iterative result: ";
    levelOrderPrint(res2);

    // Mirror Tree:
    //       1
    //      / \
    //     3   2
    //        / \
    //       5   4

    return 0;
}
