#include <iostream>
using namespace std;

struct ListNode {
    int val;
    ListNode* next;
    ListNode(int x) : val(x), next(nullptr) {}
};

ListNode* detectCycleStart(ListNode* head) {
    if (!head || !head->next) return nullptr;

    ListNode* slow = head;
    ListNode* fast = head;
    bool cycleFound = false;

    while (fast != nullptr && fast->next != nullptr) {
        slow = slow->next;
        fast = fast->next->next;
        if (slow == fast) {
            cycleFound = true;
            break;
        }
    }

    if (!cycleFound) return nullptr;

    slow = head;
    while (slow != fast) {
        slow = slow->next;
        fast = fast->next;
    }
    return slow; // cycle start node
}

void removeCycle(ListNode* head) {
    ListNode* cycleStart = detectCycleStart(head);

    if (!cycleStart) {
        cout << "No cycle to remove.\n";
        return;
    }

    // Special case: cycle start is the only node in the cycle (self-loop-ish,
    // or the whole list from head is one big loop back to head)
    if (cycleStart->next == cycleStart) {
        cycleStart->next = nullptr;
        return;
    }

    // Walk from cycleStart all the way around until we find
    // the node whose `next` points back to cycleStart
    ListNode* curr = cycleStart;
    while (curr->next != cycleStart) {
        curr = curr->next;
    }

    // curr is the last node in the cycle -- cut the link
    curr->next = nullptr;
}

// Helper to print a list (safe only for non-cyclic lists)
void printList(ListNode* head) {
    while (head) {
        cout << head->val << " ";
        head = head->next;
    }
    cout << "nullptr" << endl;
}

int main() {
    // Build list: 1 -> 2 -> 3 -> 4 -> 5 -> back to 3 (cycle)
    ListNode* n1 = new ListNode(1);
    ListNode* n2 = new ListNode(2);
    ListNode* n3 = new ListNode(3);
    ListNode* n4 = new ListNode(4);
    ListNode* n5 = new ListNode(5);

    n1->next = n2;
    n2->next = n3;
    n3->next = n4;
    n4->next = n5;
    n5->next = n3;  // cycle: 5 -> 3

    cout << "Cycle start (before removal): " << detectCycleStart(n1)->val << endl;

    removeCycle(n1);

    cout << "List after removing cycle: ";
    printList(n1);  // safe now, no more cycle

    return 0;
}