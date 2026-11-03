#include <iostream>
using namespace std;

struct ListNode {
    int val;
    ListNode* next;
    ListNode(int x) : val(x), next(nullptr) {}
};

// Two Pointer Redirect

// Walk two pointers, one starting at each list's head. 
// When a pointer reaches the end of its list, redirect it to the other list's head. 
// Because both pointers then travel the same total distance (lenA + lenB), 
// they'll arrive at the intersection point simultaneously — or both hit nullptr together 
// if there's no intersection.

ListNode* getIntersectionNode(ListNode* headA, ListNode* headB) {
    if (!headA || !headB) return nullptr;

    ListNode* pA = headA;
    ListNode* pB = headB;

    while (pA != pB) {
        pA = pA ? pA->next : headB; // reached end of A -> jump to head of B
        pB = pB ? pB->next : headA; // reached end of B -> jump to head of A
    }

    return pA; // either the intersection node, or nullptr if none
}

int main() {
    // Build shared tail: 8 -> 4 -> 5
    ListNode* shared = new ListNode(8);
    shared->next = new ListNode(4);
    shared->next->next = new ListNode(5);

    // List A: 4 -> 1 -> [shared: 8 -> 4 -> 5]
    ListNode* headA = new ListNode(4);
    headA->next = new ListNode(1);
    headA->next->next = shared;

    // List B: 5 -> 6 -> 1 -> [shared: 8 -> 4 -> 5]
    ListNode* headB = new ListNode(5);
    headB->next = new ListNode(6);
    headB->next->next = new ListNode(1);
    headB->next->next->next = shared;

    ListNode* intersection = getIntersectionNode(headA, headB);
    if (intersection) {
        cout << "Intersection at node with value: " << intersection->val << endl; // 8
    } else {
        cout << "No intersection.\n";
    }

    return 0;
}