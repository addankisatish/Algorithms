// You are given two non-empty linked lists representing two non-negative integers. 
// The digits are stored in reverse order, and each of their nodes contains a single digit. 
// Add the two numbers and return the sum as a linked list.

// You may assume the two numbers do not contain any leading zeroes, except the number 0 itself.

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
    ListNode* addTwoNumbers(ListNode* l1, ListNode* l2) {
        ListNode dummy(0);
        ListNode* tail = &dummy;
        int carry = 0;

        // Keep going while either list has digits or a carry is left over
        while (l1 || l2 || carry) {
            int val1 = l1 ? l1->val : 0;
            int val2 = l2 ? l2->val : 0;
            int sum = val1 + val2 + carry;
            
            carry = sum / 10;
            tail->next = new ListNode(sum % 10);
            tail = tail->next;

            if(l1) l1 = l1->next;
            if(l2) l2 = l2->next;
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
    vector<pair<vector<int>, vector<int>>> tests = {
        {{2,4,3}, {5,6,4}},                 // 342 + 465 = 807       -> [7,0,8]
        {{0}, {0}},                         // 0 + 0 = 0             -> [0]
        {{9,9,9,9,9,9,9}, {9,9,9,9}},       // 9999999 + 9999 = 10009998 -> [8,9,9,9,0,0,0,1]
        {{5}, {5}}                          // 5 + 5 = 10            -> [0,1]
    };
    for (auto& [a, b] : tests) {
        ListNode* l1 = build(a);
        ListNode* l2 = build(b);
        ListNode* res = s.addTwoNumbers(l1, l2);
        print(res);
        freeList(l1); freeList(l2); freeList(res);
    }
    return 0;
}