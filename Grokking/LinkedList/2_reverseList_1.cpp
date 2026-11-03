// Given a singly linked list with n nodes and two positions, left and right, 
// the objective is to reverse the nodes of the list from left to right. 
// Return the modified list.

class ListNode {
public:
    int val;
    ListNode* next;

    // Constructor
    ListNode(int val = 0, ListNode* next = nullptr);
};

ListNode* ReverseBetween(ListNode* head, int left, int right) {
    if (!head || left == right) {
        return head;
    }

    ListNode* dummy = new ListNode(0);
    dummy->next = head;
    ListNode* prev = dummy;

    // Walk `prev` to the node just before position `left`
    for (int i = 0; i < left - 1; i++) {
        prev = prev->next;
    }

    // `curr` is the first node of the sublist; it ends up last after reversal
    ListNode* curr = prev->next;

    for (int i = 0; i < right - left; i++) {
        ListNode* nextNode = curr->next;
        curr->next = nextNode->next;
        nextNode->next = prev->next;
        prev->next = nextNode;
    }

    return dummy->next;
}

/******************************************************
  
 Let's trace it on the same example: 1 -> 2 -> 3 -> 4 -> 5, left = 2, right = 4.

Before the loop

After the walk-to-prev step: prev points to node 1, curr points to node 2 (the first node of the sublist to reverse). 
curr stays fixed at node 2 for the entire loop — it never moves, it just ends up with a different next each time.

The loop runs right - left = 4 - 2 = 2 times.

Iteration 1 (i = 0)

State going in: 1 -> 2 -> 3 -> 4 -> 5, prev = 1, curr = 2

moving = curr->next;        // moving = node 3
curr->next = moving->next;  // 2->next = 4   (2 now points past 3, to 4)
moving->next = prev->next;  // 3->next = 2   (prev->next is still node 2)
prev->next = moving;        // 1->next = 3

What happened in words: node 3 got unlinked from right after curr (2), and re-inserted right after prev (1), in front of node 2.

List after this iteration: 1 -> 3 -> 2 -> 4 -> 5
(prev still 1, curr still 2 — unchanged)

Iteration 2 (i = 1)

State going in: 1 -> 3 -> 2 -> 4 -> 5, prev = 1, curr = 2

moving = curr->next;        // moving = node 4  (curr is still node 2, and 2->next is now 4)
curr->next = moving->next;  // 2->next = 5      (2 now points past 4, to 5)
moving->next = prev->next;  // 4->next = 3      (prev->next is node 3 right now)
prev->next = moving;        // 1->next = 4

Node 4 got unlinked from right after curr (2), and re-inserted right after prev (1), in front of whatever was already there (node 3).

List after this iteration: 1 -> 4 -> 3 -> 2 -> 5

Loop ends (2 iterations done, matching right - left).

Final result: 1 -> 4 -> 3 -> 2 -> 5 ✓, matching the expected output. 
  
********************************************/