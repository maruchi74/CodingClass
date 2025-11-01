// -- Serialize and Deserialize a Binary Tree --
// Using Pre Order Traversal : DFS
// Using Level Order Traversal : BFS

#include <iostream>
#include <vector>
#include <queue>
#include <string>
#include <sstream>

using std::cout;
using std::endl;
using std::vector;
using std::queue;
using std::string;
using namespace std;

class Node {
public:
    int data;
    Node *left, *right;
    Node (int x) : data(x), left(nullptr), right(nullptr) {}
};

// DFS using preoreder traversal
void serializeHelper (Node* root, string& res) 
{
    if (!root) {
        res += "null,";
        return;
    }
    res += to_string(root->data) + ",";
    serializeHelper(root->left, res);
    serializeHelper(root->right, res);
}

string serialize(Node* root)
{
    string res;
    serializeHelper(root, res);
    return res;
}

Node* deSerializeHelper(queue<string>& q)
{
    string val = q.front(); q.pop();
    if (val == "null") return nullptr;

    Node* node = new Node(stoi(val));
    node->left = deSerializeHelper(q);
    node->right = deSerializeHelper(q);

    return node;
}

Node* deSerialize(string data) 
{
    stringstream ss(data);
    string token;
    queue<string> q;
    while (getline(ss, token, ',')) q.push(token);
    return deSerializeHelper(q);
}


// BFS: using level order traversal
string serialize2(Node* root) 
{
    if (!root) return "#";
    string res = "";
    
    queue<Node*> q;
    q.push(root);

    while (!q.empty()){
        Node* curr = q.front();
        q.pop();

        if (curr == nullptr) 
            res += "#,";
        else {
            res += to_string(curr->data) + ",";
            q.push(curr->left);
            q.push(curr->right);
        }

        if (res.empty() && res.back() == ',')
            res.pop_back();
    }
    return res;
}

Node* deSerialize2(string& data) {
    if (data == "#" || data.empty()) 
        return nullptr;

    stringstream ss(data);
    string item;

    getline(ss, item, ',');
    Node* root = new Node(stoi(item));

    queue<Node*> q;
    q.push(root);

    while (!q.empty()) {
        Node* curr = q.front();
        q.pop();

        if (getline(ss, item, ',')) {
            if (item != "#") {
                Node* left = new Node(stoi(item));
                curr->left = left;
                q.push(left);
            }
        }

        if (getline(ss, item, ',')) {
            if (item != "#") {
                Node* right = new Node(stoi(item));
                curr->right = right;
                q.push(right);
            }
        }
    }
    return root;
}

// ---------- helper function ----------
// Print tree as level order
void printLevelOrder(Node *root) 
{
    if (root == nullptr) {
        cout << "N ";
        return;
    }

    queue<Node*> qq;
    qq.push(root);
    int nonNull = 1;

    while (!qq.empty() && nonNull > 0) {
    // while (!qq.empty()) {
        Node *curr = qq.front();
        qq.pop();

        if (curr == nullptr) {
            cout << "N ";
            continue;
        }
        nonNull--;

        cout << (curr->data) << " ";
        qq.push(curr->left);
        qq.push(curr->right);
        if (curr->left)
            nonNull++;
        if (curr->right)
            nonNull++;
    }
}

void deleteTree(Node* root) {
    if (root) {
        deleteTree(root->left);
        deleteTree(root->right);
        delete root;
    }
}

// ---- //
int main() 
{
    // Create a hard coded tree
    //       10
    //     /    \
    //    20    30
    //  /   \
    // 40   60

    Node* root = new Node(10);        
    root->left = new Node(20);        
    root->right = new Node(30);       
    root->left->left = new Node(40);
    root->left->right = new Node(60); 
    
    // vector<int> arr = serialize(root);
    // Node* res = deSerialize(arr);

    string arr = serialize(root);
    Node* res = deSerialize(arr);

    // string arr = serialize2(root);
    // Node* res = deSerialize2(arr);
    
    printLevelOrder(res);

    // Memory cleanup
    deleteTree(root);
    deleteTree(res);

    return 0;
}