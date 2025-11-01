// -- Middle of Singly Linked List --
// Naive approach : Two passes
// Tortoise/Hare Algorithm using two pointers of slow and fast

#include <iostream>

using std::cout;
using std::endl;

// struct Node
// {
//     int val;
//     Node *next;
//     Node() : val(0), next(nullptr) {}
//     Node(int x) : val(x), next(nullptr) {}
//     Node(int x, Node *next) : val(x), next(next) {}
// };
 
class Node
{
public:
    int data;
    Node* next;
    Node (int x) {
        this->data = x;
        this->next = nullptr;
    }
};

// Using Two Passes
Node* middleNode1(Node* head)
{
    int count = 0;
    Node* curr = head;
    while (curr != nullptr) {
        count++;
        curr = curr->next;
    }

    int mid_idx = count / 2;
    curr = head;
    for (int i = 0; i < mid_idx; i++)
        curr = curr->next;

    return curr;
}

// Using Hare and Tortoise
Node* middleNode2(Node* head)
{
    Node *slow = head, *fast = head;

    while (fast != nullptr && fast->next != nullptr) {
        fast = fast->next->next;
        slow = slow->next;
    }
    return slow;
}

// helper function
void printList(Node* node)
{
    while (node != nullptr) {
        cout << " " << node->data;
        node = node->next;
    }
}

// ---- //
int main() 
{
    // Create a hard-coded linked list:
    // 10 -> 20 -> 30 -> 40 -> 50 -> 60 
    Node* head = new Node(10);
    head->next = new Node(20);
    head->next->next = new Node(30);
    head->next->next->next = new Node(40);
    head->next->next->next->next = new Node(50);
    head->next->next->next->next->next = new Node(60);

    Node* res1 = middleNode1(head);
    Node* res2 = middleNode2(head);

    cout << "using two passes: "; printList(res1); 
    cout << endl;
    cout << "using two ponters: "; printList(res2);
    cout << endl;

    return 0;
}