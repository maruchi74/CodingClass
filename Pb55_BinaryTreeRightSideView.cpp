// === Binary Tree Right Side View ===
// Using Recursion – O(n) Time and O(n) Space
// Using Level Order Traversal – O(n) Time and O(n) Space
// Using Morris Traversal – O(n) Time and O(1) Space ??

#include <iostream>
#include <vector>
#include <queue>


using std::cout;
using std::endl;
using std::vector;
using vi = vector<int>;
using vvi = vector<vector<int>>;
using std::queue;

class Node
{
public:
    int data;
    Node *left, *right;
    Node(int x) : data(x), left(nullptr), right(nullptr) {}
};

// using recursion
void RecusiveRightView(Node* root, int level, vi& result)
{
    if (!root) return;

    if (level == result.size())
        result.push_back(root->data);

    RecusiveRightView(root->right, level+1, result);
    RecusiveRightView(root->left, level+1, result);

}
vi rightView(Node* root)
{
    vi result;
    
    RecusiveRightView(root, 0, result);

    return result;
}

// Using Level Order Traversal
vi rightView2(Node* root)
{
    vi result;

    if (root == nullptr) return result;

    queue<Node*> q;
    q.push(root);

    while (!q.empty()) {
        int levelSize = q.size();

        for (int i = 0; i < levelSize; i++) {
            Node* curr = q.front();
            q.pop();

            if (i == levelSize-1)
                result.push_back(curr->data);

            if (curr->left != nullptr)
                q.push(curr->left);
            
            if (curr->right != nullptr)
                q.push(curr->right);
        }
    }
    return result;
}

// Using Morris Traversal
vi rightView3(Node* root)
{
    vi res;
    int level = 0;

    while (root)
    {
        if (root->right)
        {
            Node* pred = root->right;
            int backDepth = 1;

            while (pred->left != nullptr && pred->left != root)
            {
                pred = pred->left;
                backDepth++;
            }

            if (pred->left == nullptr)
            {
                if (res.size() == level) 
                    res.push_back(root->data);

                pred->left = root;
                root = root->right;
                level++;
            }
            else
            {
                pred->left = nullptr;
                root = root->left;
                level -= backDepth; 
            }
        }
        else
        {
            if (res.size() == level)
                res.push_back(root->data);
            
            root = root->left;
            level++;
        }
    }
    return res;
}

// help function
void printArray(vi& arr)
{
    for (int val : arr) cout << val << " ";
    cout << endl;
}


// ---- //
int main() 
{
    // Representation of the input tree:
    //         1
    //        / \
    //       2   3
    //           / \   
    //          4   5  
    Node *root = new Node(1);
    root->left = new Node(2);
    root->right = new Node(3);
    root->right->left = new Node(4);
    root->right->right = new Node(5);

    vi result = rightView(root);
    // vi result = rightView2(root);
    // vi result = rightView3(root);
    
    printArray(result);
    
    return 0;
}