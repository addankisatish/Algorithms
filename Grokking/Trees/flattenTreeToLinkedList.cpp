#include <iostream>
#include <algorithm>
#include <queue>
using namespace std;

struct Node {
    int data;
    Node* left;
    Node* right;

    Node(int value)
        : data(value), left(nullptr), right(nullptr) {}
};

// We traverse the tree using preorder, but in reverse order
// i.e. instead of root, left and right, we do right, left and then root.

void flatten(Node* root, Node*& nextRight) {
    if(root == nullptr) {
        return;
    }

    flatten(root->right, nextRight);
    flatten(root->left, nextRight);

    root->left = NULL;
    root->right = nextRight;
    nextRight = root;
}

void flattenTree(Node* root) {
    Node *nextRight = nullptr;
    flatten(root, nextRight);
}

void printList(Node* root)
{
    while (root != nullptr) {
        cout << root->data << " -> ";
        root = root->right;
    }

    cout << "NULL\n";
}

int main()
{
    /*
             1
            / \
           2   5
          / \   \
         3   4   6

       Result:

       1 -> 2 -> 3 -> 4 -> 5 -> 6
    */

    Node* root = new Node(1);

    root->left = new Node(2);
    root->right = new Node(5);

    root->left->left = new Node(3);
    root->left->right = new Node(4);

    root->right->right = new Node(6);

    flattenTree(root);

    printList(root);

    return 0;
}