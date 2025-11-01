// -- Kth Smallest Element in a BST --
// using Inorder traversal : O(n)
// using optimzed, order-statistic tree for the Follow-up question: O(log n)
/* 
Follow-up: If the BST is modified often 
(i.e., we can do insert and delete operations) 
and you need to find the kth smallest frequently, 
how would you optimize?
*/

#include <iostream>
#include <vector>
#include <stack>

using namespace std;


struct TreeNode {
    int val;
    int size;
    TreeNode *left, *right;
    TreeNode(int x) : val(x), size(1), 
                      left(nullptr), right(nullptr) {}
};

// method 1 : using recurion in-order traversal
int inorder(TreeNode* node, int& count, int k) {
    if (!node) return -1;

    int left = inorder(node->left, count, k);
    if (left != -1) return left;
    count++;

    if (count == k) return node->val;
    
    int right = inorder(node->right, count, k);

    return right;
}

int kthSmallest_inorder(TreeNode* root, int k) {
    int count = 0;
    return inorder(root, count, k);
}


// method 2 : iterative
int kthSmallest_iterative(TreeNode* root, int k)
{
    stack<TreeNode*> st;
    TreeNode* cur = root;
    int count = 0;

    while (cur || !st.empty()) {
        while (cur) {
            st.push(cur);
            cur = cur->left;
        }
        cur = st.top();
        st.pop();
        count++;
        if (count == k) return cur->val;
        cur = cur->right;
    }

    return -1;
}

// method3: usig Morris traversal
int kthSmallest_morris(TreeNode* root, int k)
{
    int count = 0;
    TreeNode* cur = root;
    while (cur) {
        if (!cur->left) {
            count++;
            if (count == k ) return cur->val;
            cur = cur->right;
        }
        else {
            TreeNode* pre = cur->left;
            while (pre->right && pre->right != cur)
                pre = pre->right;
            
            if (!pre->right) {
                pre->right = cur;
                cur = cur->left;
            }
            else {
                pre->right = nullptr;
                count++;
                if (count == k) return cur->val;
                cur = cur->right;
            }
        }
    }

    return -1;
}


int main() {
    
    // Binary search tree
    //      20
    //    /   \
    //   8     22
    //  / \
    // 4   12
    //    /  \
    //   10   14
    TreeNode* root = new TreeNode(20);
    root->left = new TreeNode(8);
    root->right = new TreeNode(22);
    root->left->left = new TreeNode(4);
    root->left->right = new TreeNode(12);
    root->left->right->left = new TreeNode(10);
    root->left->right->right = new TreeNode(14);
    int k = 3;

    cout << kthSmallest_inorder(root, k) << endl;
    cout << kthSmallest_iterative(root, k) << endl;
    cout << kthSmallest_morris(root, k) << endl;

    return 0;
}

/*
class KthSmallest_Size {
public:
    TreeNode* root;

    KthSmallest_Size() : root(nullptr) {}

    int getSize(TreeNode* node) {
        return node ? node->size : 0;
    }
    void updateSize(TreeNode* node) {
        if (node) {
            node->size = getSize(node->left) + 
                         getSize(node->right) + 1;
        }
    }
    TreeNode* insert(TreeNode* node, int val) {
        if (!node) return new TreeNode(val);
        if (val < node->val) 
            node->left = insert(node->left, val);
        else 
            node->right = insert(node->right, val);
        updateSize(node);
        return node;
    }
    void insert(int val) {
        root = insert(root, val);
    }

        // kth smallest 탐색
    int kthSmallest(TreeNode* node, int k) {
        if (!node) return -1;
        int leftSize = getSize(node->left);
        if (k == leftSize + 1) return node->val;
        else if (k <= leftSize) return kthSmallest(node->left, k);
        else return kthSmallest(node->right, k - leftSize - 1);
    }

    int kthSmallest(int k) {
        return kthSmallest(root, k);
    }

};

int main() {
    // 공통 BST 생성
    TreeNode* root = new TreeNode(5);
    root->left = new TreeNode(3);
    root->right = new TreeNode(6);
    root->left->left = new TreeNode(2);
    root->left->right = new TreeNode(4);
    root->left->left->left = new TreeNode(1);

    // ✅ 방법 1 테스트 (중위순회)
    KthSmallest_Inorder solver1;
    cout << "[방법 1: Inorder] 1st smallest: " << solver1.kthSmallest(root, 1) << endl; // 1
    KthSmallest_Inorder solver2;
    cout << "[방법 1: Inorder] 3rd smallest: " << solver2.kthSmallest(root, 3) << endl; // 3

    // ✅ 방법 2 테스트 (size 유지)
    KthSmallest_Size bst;
    bst.insert(5);
    bst.insert(3);
    bst.insert(6);
    bst.insert(2);
    bst.insert(4);
    bst.insert(1);

    cout << "[방법 2: Size 유지] 1st smallest: " << bst.kthSmallest(1) << endl; // 1
    cout << "[방법 2: Size 유지] 3rd smallest: " << bst.kthSmallest(3) << endl; // 3
    cout << "[방법 2: Size 유지] 6th smallest: " << bst.kthSmallest(6) << endl; // 6

    return 0;
}
*/

// class Node {
// public:
//     int data;
//     Node *left, *right;
//     Node(int x) : data(x), left(nullptr), right(nullptr) {}
// };

// // inorder traversal
// int kthSmallestRecur(Node* root, int& cnt, int k) {
//     if (root == nullptr) return -1;

//     int left = kthSmallestRecur(root->left, cnt, k);
    
//     if (left != -1) return left;

//     cnt++;

//     if (cnt == k) return root->data;

//     int right = kthSmallestRecur(root->right, cnt, k);

//     return right;
// }

// int kthSmallest(Node* root, int k) {
//     int cnt = 0;
//     return kthSmallestRecur(root, cnt, k);
// }


/*
// Using Augmented Tree
// Follow-up : what if insert/delete oftenly? - Order Statistics Tree 
class Node {
public:
    int data;
    int lCount; ////// <------ assumption
    Node *left, *right;
    Node(int x, int l) : data(x), lCount(l), left(nullptr), right(nullptr) {}
};

int kthSmallest_fu(Node* root, int k) 
{
    if (!root) return -1;
    int leftSize = root->left ? root->left->lCount+1 : 0;

    if (k == leftSize + 1) 
        return root->data;
    else if (k <= leftSize)
        return kthSmallest_fu(root->left, k);
    else 
        return kthSmallest_fu(root->right, k - leftSize - 1);
}


////////////
int main() 
{
    // Binary search tree
    //      20
    //    /   \
    //   8     22
    //  / \
    // 4   12
    //    /  \
    //   10   14
    Node* root = new Node(20, 5);
    root->left = new Node(8, 1);
    root->right = new Node(22, 0);
    root->left->left = new Node(4, 0);
    root->left->right = new Node(12, 1);
    root->left->right->left = new Node(10, 0);
    root->left->right->right = new Node(14, 0);
    int k = 3;


    cout << "k-th smallest is: " << kthSmallest_fu(root, k) << endl;

    return 0;
}
*/