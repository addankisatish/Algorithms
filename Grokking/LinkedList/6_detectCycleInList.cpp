#include <iostream>
using namespace std;

struct ListNode {
    int val;
    ListNode* next;
    ListNode(int x) : val(x), next(nullptr) {}
};

// Floyd's Cycle Detection (Tortoise and Hare)

// Same slow/fast pointer idea as finding the middle — but this time, 
// if there's a cycle, fast will eventually lap slow and they'll meet at the same node. 
// If there's no cycle, fast simply reaches nullptr first.

bool hasCycle(ListNode* head) {
    if (!head) return false;

    ListNode* slow = head;
    ListNode* fast = head;

    while (fast != nullptr && fast->next != nullptr) {
        slow = slow->next;
        fast = fast->next->next;

        if (slow == fast) {
            return true; // they met -> cycle exists
        }
    }

    return false; // fast reached the end -> no cycle
}