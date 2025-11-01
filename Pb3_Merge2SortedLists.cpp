// == Merge Two Sorted Lists ==
// [Better Approach] Using Recursive Merge - O(n+m) Time and O(n+m) Space
// [Efficient Approach] Using Iterative Merge - O(n+m) Time and O(1) Space
// 

#include <iostream>
#include <vector>

using std::cout;
using std::endl;
using std::vector;
using vint = vector<int>;

struct ListNode 
 {
    int val;
    ListNode* next;
    ListNode() : val(0), next(nullptr) {}
    ListNode(int x) : val(x), next(nullptr) {}
    ListNode(int x, ListNode* next) : val(x), next(next) {}
};

/*
vint merge2SortedLists(const vint& v1, int s1, const vint& v2, int s2, int sm)
{
   int idx1 = 0;
   int idx2 = 0;
   int idxM = 0; 
   vint arrMerge(sm, 0);
   
   while(idx1 < s1 && idx2 < s2)
   {
       if(v1[idx1] < v2[idx2]) 
            arrMerge[idxM++] = v1[idx1++];
       else 
            arrMerge[idxM++] = v2[idx2++];
    }
   
    while(idx1 < s1) arrMerge[idxM++] = v1[idx1++];

    while(idx2 < s2) arrMerge[idxM++] = v2[idx2++];
   
    return arrMerge;
}
*/

// recurion
ListNode* mergeTwoLists1(ListNode* head1, ListNode* head2) 
{
    if (!head1) return head2;
    if (!head2) return head1;
    if (head1->val < head2->val) {
        head1->next = mergeTwoLists1(head1->next, head2);
        return head1;
    }
    else {
        head2->next = mergeTwoLists1(head1, head2->next);
        return head2;
    }
}

// iterative approach
ListNode* mergeTwoLists2(ListNode* head1, ListNode* head2) 
{
    ListNode* dummy = new ListNode(-1);
    ListNode* curr = dummy;

    while (head1 != nullptr && head2 != nullptr) {
        if (head1->val <= head2->val) {
            curr->next = head1;
            head1 = head1->next;
        }
        else {
            curr->next = head2;
            head2 = head2->next;
        }
        curr = curr->next;
    }

    if (head1 != nullptr) 
        curr->next = head1;
    else 
        curr->next = head2;

    return dummy->next;
}

// ---- help functions ------
ListNode* creatList(const vector<int>& nums)
{
    if (nums.empty()) return nullptr;

    ListNode* head = new ListNode(nums[0]);
    ListNode* current = head;
    for (size_t i = 1; i < nums.size(); i++) {
        current->next = new ListNode(nums[i]);
        current = current->next;
    }
    return head;
}

void printList(ListNode* head) 
{
    while (head != nullptr) {
        cout << head->val;
        if (head->next != nullptr)
            cout << " -> ";
        head = head->next;
    }
    cout << endl;
}

// ---- //
int main()
{
    /*
    // -- merge arrays --
    vector<int> v1{1, 3, 5, 7}, v2{2, 6, 8, 10, 14};

    int size1 = v1.size();
    int size2 = v2.size();
    int size_m = size1 + size2;

    vint res = merge2SortedLists(v1, size1, v2, size2, size_m);
    // for (int i = 0; i < size_m; i++) cout << res[i] << ' ';
    for (auto& ele : res) cout << ele << ' ';
    */
    
    // // 5 -> 10 -> 15 -> 40
    // ListNode* head1 = new ListNode(5);
    // head1->next = new ListNode(10);
    // head1->next->next = new ListNode(15);
    // head1->next->next->next = new ListNode(40);

    // // 2 -> 3 -> 20
    // ListNode* head2 = new ListNode(2);
    // head2->next = new ListNode(3);
    // head2->next->next = new ListNode(20);
    
    vector<int> list1 = {5,10,15,40};
    vector<int> list2 = {2,3,20};

    ListNode* head1 = creatList(list1);
    ListNode* head2 = creatList(list2);

    ListNode* res = mergeTwoLists1(head1, head2);
    // ListNode* res = mergeTwoLists2(head1, head2);
    printList(res);


    return 0;
}