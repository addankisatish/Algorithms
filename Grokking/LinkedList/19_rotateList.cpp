// Given the head of a linked list, rotate the list to the right by k places.

#include <iostream>
#include <vector>
using namespace std;

struct ListNode {
    int val;
    ListNode* next;
    ListNode(int x) : val(x), next(nullptr) {}
};

class Solution {
public:
    ListNode* rotateRight(ListNode* head, int k) {
        if (!head || !head->next || k == 0) return head;

        // 1. Find the length and the tail
        int len = 1;
        ListNode* tail = head;
        while (tail->next) {
            tail = tail->next;
            len++;
        }

        // 2. Reduce k; rotating by len brings the list back to where it started
        k %= len;
        if (k == 0) return head;

        // 3. Join the tail to the head to make a ring
        tail->next = head;

        // 4. The new tail is (len - k) steps from the start
        ListNode* newTail = head;
        for (int i = 1; i < len - k; i++)
            newTail = newTail->next;

        // 5. Break the ring
        ListNode* newHead = newTail->next;
        newTail->next = nullptr;
        return newHead;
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
    vector<pair<vector<int>, int>> tests = {
        {{1,2,3,4,5}, 2},   // -> [4,5,1,2,3]
        {{0,1,2},     4},   // -> [2,0,1]
        {{1,2},       2},   // -> [1,2]
        {{},          3},   // -> []
        {{7},         5}    // -> [7]
    };
    for (auto& [v, k] : tests) {
        ListNode* res = s.rotateRight(build(v), k);
        print(res);
        freeList(res);
    }
    return 0;
}