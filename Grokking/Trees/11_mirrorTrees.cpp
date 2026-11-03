#include <iostream>
#include <algorithm>
using namespace std;

struct Node {
    int data;
    Node* left;
    Node* right;

    Node(int value)
        : data(value), left(nullptr), right(nullptr) {}
};

bool identicalTrees(Node* t1, Node* t2) {
    if(t1 == nullptr && t2 == nullptr) {
        return true;
    }
    if(t1 == nullptr || t2 == nullptr) {
        return false;
    }
    if(t1->data != t2->data) {
        return false;
    }
    return identicalTrees(t1->left, t2->right) && identicalTrees(t1->right, t2->left);
}