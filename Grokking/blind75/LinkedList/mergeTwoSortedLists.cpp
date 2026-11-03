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

ListNode* mergeTwoLists(ListNode* list1, ListNode* list2) {
        
    // Create a dummy node
    ListNode dummy(0);
    ListNode *node = &dummy;

    while(list1 && list2) {
        if(list1->val < list2->val) {
            node->next = list1;
            list1 = list1->next;
        } else {
            node->next = list2;
            list2 = list2->next;
        }
        node = node->next;
    }

    if(list1) {
        node->next = list1;
    }
    if(list2) {
        node->next = list2;
    }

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
    ListNode* l1 = build({1, 2, 4});
    ListNode* l2 = build({1, 3, 4});

    cout << "list1 = "; printList(l1);
    cout << "list2 = "; printList(l2);

    ListNode* result = mergeTwoLists(l1, l2);

    cout << "merged = "; printList(result);

    return 0;
}