#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* next;

    Node(int value) : data(value), next(nullptr) {}
};

Node* swapPairs(Node* head) {

    Node dummy(0);
    dummy.next = head;

    Node* prev = &dummy;

    while (prev->next != nullptr &&
           prev->next->next != nullptr) {

        Node* first = prev->next;
        Node* second = first->next;

        // Swap the two nodes
        first->next = second->next;
        second->next = first;
        prev->next = second;

        // Move to the next pair
        prev = first;
    }

    return dummy.next;
}

void printList(Node* head) {
    while (head != nullptr) {
        cout << head->data;

        if (head->next != nullptr)
            cout << " -> ";

        head = head->next;
    }

    cout << '\n';
}

int main() {

    Node* head = new Node(1);
    head->next = new Node(2);
    head->next->next = new Node(3);
    head->next->next->next = new Node(4);
    head->next->next->next->next = new Node(5);

    cout << "Before: ";
    printList(head);

    head = swapPairs(head);

    cout << "After : ";
    printList(head);

    return 0;
}