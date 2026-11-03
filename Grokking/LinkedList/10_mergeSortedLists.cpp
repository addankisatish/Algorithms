// Merge two sorted singly linked lists into one sorted list.
#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* next;
    Node(int val) : data(val), next(nullptr) {}
};

Node* mergeTwoLists(Node* l1, Node* l2) {
    Node dummy(0);          // dummy head simplifies edge cases
    Node* tail = &dummy;

    while (l1 && l2) {
        if (l1->data <= l2->data) {
            tail->next = l1;
            l1 = l1->next;
        } else {
            tail->next = l2;
            l2 = l2->next;
        }
        tail = tail->next;
    }

    // attach whichever list still has nodes left
    tail->next = l1 ? l1 : l2;

    return dummy.next;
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
    Node* l1 = buildList({1, 3, 5, 7, 8});
    Node* l2 = buildList({2, 4, 6, 9, 10});

    cout << "List 1: "; printList(l1);
    cout << "List 2: "; printList(l2);

    Node* merged = mergeTwoLists(l1, l2);

    cout << "Merged: "; printList(merged);

    freeList(merged);   // frees all nodes, since l1/l2 are now part of it
    return 0;
}