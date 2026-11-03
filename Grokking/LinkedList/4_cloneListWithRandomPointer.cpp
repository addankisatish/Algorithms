#include <iostream>
#include <unordered_map>
using namespace std;

class Node {
public:
    int val;
    Node* next;
    Node* random;
    
    Node(int _val) {
        val = _val;
        next = nullptr;
        random = nullptr;
    }
};

Node* copyRandomList(Node* head) {
    if (!head) return nullptr;

    unordered_map<Node*, Node*> oldToNew;

    // Pass 1: create all new nodes, map original -> copy
    Node* curr = head;
    while (curr) {
        oldToNew[curr] = new Node(curr->val);
        curr = curr->next;
    }

    // Pass 2: wire up next and random pointers using the map
    curr = head;
    while (curr) {
        oldToNew[curr]->next = curr->next ? oldToNew[curr->next] : nullptr;
        oldToNew[curr]->random = curr->random ? oldToNew[curr->random] : nullptr;
        curr = curr->next;
    }
    return oldToNew[head];
}