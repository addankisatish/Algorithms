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

ListNode* removeNthNode(ListNode* head, int n) {
    ListNode dummy(0, head);

    ListNode *fast = &dummy;
    ListNode *slow = &dummy;

    // Go over n nodes
    for(int i = 0; i <= n; i++) {
        if(fast) {
            fast = fast->next;
        } else {
            cout << "There are less than n nodes in the list." << endl;
        }
    }

    while(fast != nullptr) {
        slow = slow->next;
        fast = fast->next;
    }

    // slow is now right before the node to remove
    ListNode *toBeDeleted = slow->next;
    slow->next = slow->next->next;

    delete toBeDeleted;

    return dummy.next;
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

    removeNthNode(l1, 2);

    cout << "reorderlist = "; printList(l1);

    return 0;
}