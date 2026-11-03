class ListNode {
public:
    int val;
    ListNode* next;

    // Constructor
    ListNode(int val = 0, ListNode* next = nullptr);
};

ListNode* Reverse(ListNode* head) 
{
    ListNode* prev = nullptr;
    ListNode* next = nullptr;
    ListNode* curr = head;

    while (curr != nullptr) {
        next = curr->next;
        curr->next = prev;
        prev = curr;
        curr = next;
    }

    head = prev;
    return head;
}