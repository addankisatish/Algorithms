// Given the head of a sorted linked list, delete all nodes that have duplicate numbers, 
// leaving only distinct numbers from the original list. Return the linked list sorted as well.

#include <iostream>
#include <vector>
using namespace std;

struct ListNode {
    int val;
    ListNode* next;
    ListNode(int x) : val(x), next(nullptr) {}
};

// Dummy node: If the first values are duplicates, the head itself gets deleted. 
// Starting from a dummy node in front of the list means that case needs no special handling.

// prev: This always points to the last node that has been confirmed as distinct.
// When a duplicate run starts (the current value equals the next one), the code skips every node with that
// value and frees each one. Then it links prev->next to the first node after the run.
// Otherwise the current node is distinct, so prev moves forward to it.
// The list stays sorted because nodes are only removed, never reordered.

class Solution {
public:
    ListNode* deleteDuplicates(ListNode* head) {
        ListNode dummy(0);
        dummy.next = head;
        ListNode* prev = &dummy;   // last node known to be distinct

        while (head) {
            if (head->next && head->val == head->next->val) {
                int dup = head->val;
                // Skip (and free) every node with this value
                while (head && head->val == dup) {
                    ListNode* tmp = head;
                    head = head->next;
                    delete tmp;
                }
                prev->next = head;   // unlink the whole duplicate run
            } else {
                prev = head;         // head is distinct, keep it
                head = head->next;
            }
        }
        return dummy.next;
    }
};

// Helpers for testing
ListNode* build(const vector<int>& v) {
    ListNode dummy(0);
    ListNode* cur = &dummy;
    for (int x : v) { cur->next = new ListNode(x); cur = cur->next; }
    return dummy.next;
}

void print(ListNode* head) {
    cout << "[";
    for (ListNode* p = head; p; p = p->next)
        cout << p->val << (p->next ? "," : "");
    cout << "]\n";
}

void freeList(ListNode* head) {
    while (head) { ListNode* t = head; head = head->next; delete t; }
}

int main() {
    Solution s;
    vector<vector<int>> tests = {
        {1,2,3,3,4,4,5},   // -> [1,2,5]
        {1,1,1,2,3},       // -> [2,3]
        {1,1},             // -> []
        {},                // -> []
        {1,2,2}            // -> [1]
    };
    for (auto& t : tests) {
        ListNode* res = s.deleteDuplicates(build(t));
        print(res);
        freeList(res);
    }
    return 0;
}