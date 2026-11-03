#include <iostream>
using namespace std;

struct ListNode {
    int val;
    ListNode* next;
    ListNode(int x) : val(x), next(nullptr) {}
};

// Check if at least k nodes exist starting from head
bool hasKNodes(ListNode* head, int k) {
    while (head && k > 0) {
        head = head->next;
        k--;
    }
    return k == 0;
}

ListNode* reverseKGroup(ListNode* head, int k) {
    if (!hasKNodes(head, k)) return head; // fewer than k left, leave as-is

    ListNode* prev = nullptr;
    ListNode* curr = head;
    int count = 0;

    // Reverse exactly k nodes
    while (curr && count < k) {
        ListNode* nextTemp = curr->next;
        curr->next = prev;
        prev = curr;
        curr = nextTemp;
        count++;
    }

    // 'curr' now points to the start of the next group
    // 'head' is now the TAIL of this reversed group -- connect it
    // to the recursively-reversed remainder
    // 1 → 2 → 3 → 4 → ..., k = 3
    // 3 -> 2 -> 1 -> nullptr after first pass and head is pointing to 1
    head->next = reverseKGroup(curr, k);

    return prev; // new head of this reversed group
}


ListNode* buildList(int arr[], int n) {
    if (n == 0) return nullptr;
    ListNode* head = new ListNode(arr[0]);
    ListNode* curr = head;
    for (int i = 1; i < n; i++) {
        curr->next = new ListNode(arr[i]);
        curr = curr->next;
    }
    return head;
}

void printList(ListNode* head) {
    while (head) {
        cout << head->val << " -> ";
        head = head->next;
    }
    cout << "nullptr" << endl;
}

int main() {
    int arr[] = {1,2,3,4,5,6,7,8};
    ListNode* head = buildList(arr, 8);

    cout << "Original: "; printList(head);

    ListNode* result = reverseKGroup(head, 3);

    cout << "Reversed in groups of 3: "; printList(result);
    // 3 2 1 -> 6 5 4 -> 7 8 (leftover, fewer than 3, untouched)

    return 0;
}