// == Linked List Cycle ==
// using hashset --
// using Floyd's algorithm --

#include <iostream>
#include <vector>
#include <unordered_set>

using std::cout;
using std::endl;
using std::vector;
using std::unordered_set;

class Node
{
public:
    int data;
    Node* next;
    Node(int x) 
    {
        this->data = x;
        this->next = nullptr;
    }
};

// using hash set O(n) / O(n)
bool detectLoop1(Node* head)
{
    unordered_set<Node*> st;

    while (head != nullptr)
    {
        if (st.find(head) != st.end()) return true;

        st.insert(head); // at hash set
        head = head->next;
    }
    return false;
}

// using Floyd's algorithm O(n) / O(1)
bool detectLoop2(Node* head)
{
    Node* slow = head;
    Node* fast = head;

    // while (slow && fast && fast->next)
    while (fast && fast->next)
    {
        slow = slow->next;
        fast = fast->next->next;

        if (slow == fast) return true;
    }
    return false;
}


// ---- //
int main()
{
    // linked list: 1->3->4
    Node* head = new Node(1);
    head->next = new Node(3);
    head->next->next = new Node(4);

    // create a loop
    head->next->next->next = head->next;

    if (detectLoop1(head)) cout << "true";
    else cout << "false";
    cout << endl;

    if (detectLoop2(head)) cout << "true";
    else cout << "false";
    cout << endl;


    return 0;
}