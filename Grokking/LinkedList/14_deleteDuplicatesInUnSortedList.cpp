// Remove duplicates from an UNSORTED singly linked list,
// keeping only the first occurrence of each value.
// e.g. 4 -> 2 -> 4 -> 1 -> 2 -> 5  becomes  4 -> 2 -> 1 -> 5

#include <iostream>
#include <unordered_set>
using namespace std;

struct Node {
    int data;
    Node* next;
    Node(int val) : data(val), next(nullptr) {}
};

// Approach 1: O(n) time, O(n) extra space (hash set of seen values)
Node* deleteDuplicates(Node* head) {
    if (!head) return head;

    unordered_set<int> seen;
    Node* cur = head;
    seen.insert(cur->data);

    while (cur->next) {
        if (seen.count(cur->next->data)) {
            Node* dup = cur->next;
            cur->next = dup->next;   // skip over duplicate
            delete dup;
        } else {
            seen.insert(cur->next->data);
            cur = cur->next;
        }
    }

    return head;
}

// Approach 2: O(n^2) time, O(1) extra space (no hash set / array allowed)
Node* deleteDuplicatesNoExtraSpace(Node* head) {
    for (Node* cur = head; cur; cur = cur->next) {
        Node* runner = cur;
        while (runner->next) {
            if (runner->next->data == cur->data) {
                Node* dup = runner->next;
                runner->next = dup->next;
                delete dup;
            } else {
                runner = runner->next;
            }
        }
    }
    return head;
}

Node* buildList(initializer_list<int> vals) {
    Node dummy(0);
    Node* tail = &dummy;
    for (int v : vals) {
        tail->next = new Node(v);
        tail = tail->next;
    }
    return dummy.next;
}

void printList(Node* head) {
    for (Node* cur = head; cur; cur = cur->next)
        cout << cur->data << (cur->next ? " -> " : "\n");
}

void freeList(Node* head) {
    while (head) {
        Node* tmp = head;
        head = head->next;
        delete tmp;
    }
}

int main() {
    Node* list1 = buildList({4, 2, 4, 1, 2, 5, 1});
    cout << "Original: "; printList(list1);
    Node* result1 = deleteDuplicates(list1);
    cout << "Deduped (hash set): "; printList(result1);
    freeList(result1);

    Node* list2 = buildList({4, 2, 4, 1, 2, 5, 1});
    cout << "\nOriginal: "; printList(list2);
    Node* result2 = deleteDuplicatesNoExtraSpace(list2);
    cout << "Deduped (no extra space): "; printList(result2);
    freeList(result2);

    return 0;
}