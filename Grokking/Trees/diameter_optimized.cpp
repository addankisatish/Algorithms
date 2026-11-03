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

// Returns height of the subtree.
// Updates diameter while calculating height.
int height(Node* root, int& diameter)
{
    if (root == nullptr)
        return 0;

    int leftHeight = height(root->left, diameter);
    int rightHeight = height(root->right, diameter);

    // Diameter passing through the current node.
    // Here diameter is measured in number of EDGES.
    diameter = max(diameter, leftHeight + rightHeight);

    // Height of current subtree
    return 1 + max(leftHeight, rightHeight);
}

int findDiameter(Node* root)
{
    int diameter = 0;
    height(root, diameter);

    return diameter;
}

int main()
{
    /*
              1
             / \
            2   3
           / \
          4   5
         /     \
        6       7

    Longest path:

        6 -> 4 -> 2 -> 5 -> 7

    Diameter = 4 edges
    */

    Node* root = new Node(1);

    root->left = new Node(2);
    root->right = new Node(3);

    root->left->left = new Node(4);
    root->left->right = new Node(5);

    root->left->left->left = new Node(6);
    root->left->right->right = new Node(7);

    cout << "Diameter = " << findDiameter(root) << '\n';

    return 0;
}