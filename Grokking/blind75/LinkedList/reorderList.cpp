#include <iostream>
#include <vector>
using namespace std;

struct ListNode {
      int val;
      ListNode *next;
      ListNode() : val(0), next(nullptr) {}
      ListNode(int x) : val(x), next(nullptr) {}
      ListNode(int x, ListNode *next) : val(x), next(next) {}
 };

void reorderList(ListNode* head) {
        // Find the middle of the list
        ListNode *slow = head;
        ListNode *fast = head;

        while(fast != nullptr && fast->next != nullptr) {
            slow = slow->next;
            fast = fast->next->next;
        }

        ListNode *curr = slow;
        ListNode *prev = nullptr;
        while(curr != nullptr) {
            ListNode *temp = curr->next;
            curr->next = prev;
            prev = curr;
            curr = temp;
        }
        
        ListNode* list2 = prev;
        ListNode* list1 = head;

        while(list2->next) {
            ListNode *temp = list1->next;
            list1->next = list2;
            list1 = temp;
            temp = list2->next;
            list2->next = list1;
            list2 = temp;
        }
        //return head;
}

// Build a linked list from a vector, e.g. build({1,2,4}) -> 1->2->4->nullptr
ListNode* build(vector<int> vals) {
    ListNode dummy(0);
    ListNode* tail = &dummy;
    for (int x : vals) {
        tail->next = new ListNode(x);
        tail = tail->next;
    }
    return dummy.next;
}

// Print a linked list as [1,2,3]
void printList(ListNode* head) {
    cout << "[";
    while (head) {
        cout << head->val;
        if (head->next) cout << ",";
        head = head->next;
    }
    cout << "]" << endl;
}

int main() {
    ListNode* l1 = build({0, 1, 2, 3, 4, 5, 6});
  
    cout << "list = "; printList(l1);

    reorderList(l1);

    cout << "reorderlist = "; printList(l1);

    return 0;
}