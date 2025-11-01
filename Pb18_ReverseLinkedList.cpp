// == Reverse Linked List ==
// iteration w/ SLL
// recursion w/ SLL
// DLL
// std::list

#include <iostream>
#include <list>
#include <string>

using std::cout;
using std::endl;
using std::list;
using std::string;

class Node
{
public:
    int data;
    Node* next;
    Node* prev;
    Node(int x) : data(x), next(nullptr), prev(nullptr) {}
};

// using iteraion with SLL
Node* reverseListSingly_iter(Node* head)
{
    Node* curr = head;
    Node* prev = nullptr;
    Node* next;

    while (curr != nullptr) {
        // Store next
        next = curr->next;

        // Reverse current node's next pointer
        curr->next = prev;

        // Move pointers one position ahead
        prev = curr;
        curr = next;
    }
    return prev;
}

// using recursion with SLL
Node* reverseListSingly_rec(Node* head)
{
    if (head == nullptr || head->next == nullptr)
        return head;

    Node* new_head = reverseListSingly_rec(head->next);
    head->next->next = head;
    head->next = nullptr;

    return new_head;
}

// using DLL
Node* reverseListDoubly(Node* head)
{
    if (head == nullptr || head->next == nullptr)
        return head;
  
    Node* curr = head;
    Node* temp = nullptr;
    Node* new_head = nullptr;

    while (curr != nullptr)
    {
        temp = curr->next;
        curr->next = curr->prev;
        curr->prev = temp;

        if (curr->prev == nullptr)
            new_head = curr;

        curr = temp;
    }
    return new_head;
}

// helper function
void printList(Node* node)
{
    while (node != nullptr)
    {
        cout << " " << node->data;
        node = node->next;
    }
}

void print_list(const list<int>& lst, const string& description)
{
    cout << description << ": ";
    for (int val : lst) cout << val << " ";

    cout << endl;

}

int main() {

    // Create a hard-coded linked list:
    // 1 -> 2 -> 3 -> 4 -> 5
       
    Node *head = new Node(1);
    head->next = new Node(2);
    head->next->next = new Node(3);
    head->next->next->next = new Node(4);
    head->next->next->next->next = new Node(5);
    
    /*
    Node* head = new Node(1);
    Node* n2 = new Node(2);
    Node* n3 = new Node(3);
    Node* n4 = new Node(4);
    Node* n5 = new Node(5);

    head->next = n2;
    n2->prev = head; n2->next = n3;
    n3->prev = n2; n3->next = n4;
    n4->prev = n3; n4->next = n5;
    n5->prev = n4;
    */

    cout << "Given Linked list:";
    printList(head);

    head = reverseListSingly_iter(head);
    // head = reverseListSingly_rec(head);
    // head = reverseListDoubly(head);

    cout << "\nReversed Linked List:";
    printList(head);
    cout << endl;

    /*
    // using std::list
    list<int> my_list;
    my_list.push_back(1);
    my_list.push_back(2);
    my_list.push_back(3);
    my_list.push_back(4);
    my_list.push_back(5);

    print_list(my_list, "Original List");

    my_list.reverse();
    print_list(my_list, "Reversed List");
    */

    return 0;
}