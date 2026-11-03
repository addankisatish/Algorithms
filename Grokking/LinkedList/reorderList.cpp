// Step 1: Find the middle node:
// 
// We use two pointers to find the middle node, slow and fast.
// The slow pointer moves one step at a time: slow = slow→next.
// The fast pointer moves two steps at a time: fast = fast→next→next.
// This way when the fast pointer reaches the end of the LinkedList, 
// the slow pointer points at the middle node.
//
// Step 2: Reverse the second part of the list:
// 
// We traverse the list from the middle node till the end of the linked list using the slow pointer.
// We save the neighbors of each node.
// The prev pointer points at the previous node and tmp points at curr→next.
//
// Step 3: Merge lists:

// We start by taking the first node of the first and second half of the linked list. 
// Let’s call them first and second respectively. We also save their successors.

// While traversing the list, we set first→next = second, and point second→next at the successor 
// of the first node. The first iteration is completed here.

// Now we move to the successors of the previously saved nodes for the next iteration.

class ListNode {
public:
    int val;
    ListNode* next;

    // Constructor
    ListNode(int val = 0, ListNode* next = nullptr);
};

ListNode* ReorderList(ListNode *head)
{
    if (!head)
        return head;
    
    ListNode *slow = head;
    ListNode *fast = head;

    while (fast && fast->next)
    {
        slow = slow->next;
        fast = fast->next->next;
    }

    ListNode *prev = nullptr;
    ListNode *curr = slow;
    ListNode *tmp;

    while (curr)
    {
        tmp = curr->next;
        curr->next = prev;
        prev = curr;
        curr = tmp;
    }

    ListNode *first = head;
    ListNode *second = prev;

    while (second->next)
    {
        tmp = first->next;
        first->next = second;
        first = tmp;
        tmp = second->next;
        second->next = first;
        second = tmp;
    }

    return head;
}