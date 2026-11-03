#include <iostream>
#include <vector>

class ListNode {
public:
    int val;
    ListNode* next;

    // Constructor
    ListNode(int val = 0, ListNode* next = nullptr);
};

std::vector<ListNode*> ReverseLinkedList(ListNode* head, int k) {
    ListNode *curr = head;
    ListNode *prev = nullptr;
    ListNode *next = nullptr;

    for(int i = 0; i < k; ++i) {
        next = curr->next;
        curr->next = prev;
        prev = curr;
        curr = next;
    }
    return {prev, curr};
}

ListNode* ReverseKGroups(ListNode* head, int k) {
    ListNode* dummy = new ListNode(0);
    dummy->next = head;

    ListNode* ptr = dummy;

    while(ptr != nullptr) {
        ListNode *tracker = ptr;

        // Move the tracker k nodes
        for(int i = 0; i < k; ++i) {
            if(tracker == nullptr) {
                break;
            }
            tracker = tracker->next;
        }

        if(tracker == nullptr) {
            break;
        }

        std::vector<ListNode*> updatedNodes = ReverseLinkedList(ptr->next, k);

        ListNode *previous = updatedNodes[0];
        ListNode *current = updatedNodes[1];

        ListNode* last_node_of_reversed_group = ptr->next;
        last_node_of_reversed_group->next = current;

        ptr->next = previous;
        ptr = last_node_of_reversed_group;
    }

    return dummy->next;

}