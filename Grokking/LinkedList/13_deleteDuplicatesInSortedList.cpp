// Remove duplicate values from a sorted singly linked list,
// keeping only the first occurrence of each value.
// e.g. 1 -> 1 -> 2 -> 3 -> 3 -> 3 -> 4  becomes  1 -> 2 -> 3 -> 4

#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* next;
    Node(int val) : data(val), next(nullptr) {}
};

Node* deleteDuplicates(Node* head) {
    Node* cur = head;

    while (cur && cur->next) {
        if (cur->data == cur->next->data) {
            Node* dup = cur->next;
            cur->next = dup->next;   // skip over the duplicate
            delete dup;              // free it, since it's sorted-list dedup
        } else {
            cur = cur->next;         // only advance when no duplicate found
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
    Node* list1 = buildList({1, 1, 2, 3, 3, 3, 4});
    cout << "Original: "; printList(list1);
    Node* result1 = deleteDuplicates(list1);
    cout << "Deduped:  "; printList(result1);
    freeList(result1);

    Node* list2 = buildList({1, 1, 1, 1});
    cout << "\nOriginal: "; printList(list2);
    Node* result2 = deleteDuplicates(list2);
    cout << "Deduped:  "; printList(result2);
    freeList(result2);

    return 0;
}