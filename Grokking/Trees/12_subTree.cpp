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
    return identicalTrees(t1->left, t2->left) && identicalTrees(t1->right, t2->right);
}

bool isSubTree(Node* root, Node* subtree) {

    // Empty tree is considered a subtree.
    if (subtree == nullptr)
        return true;

    if (root == nullptr)
        return false;
  
    if(identicalTrees(root, subtree)) {
        return true;
    }

    return isSubTree(root->left, subtree) || isSubTree(root->right, subtree);
}

int main()
{
    /*
            Main Tree

                3
               / \
              4   5
             / \
            1   2

        Subtree

              4
             / \
            1   2
    */

    Node* root = new Node(3);
    root->left = new Node(4);
    root->right = new Node(5);
    root->left->left = new Node(1);
    root->left->right = new Node(2);

    Node* subRoot = new Node(4);
    subRoot->left = new Node(1);
    subRoot->right = new Node(2);

    if (isSubTree(root, subRoot))
        cout << "It is a subtree\n";
    else
        cout << "It is NOT a subtree\n";

    return 0;
}