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

int maxWidth(Node *root) {
    if (root == nullptr) {
        return 0;
    }

    // for level 0, index of root in CBT array is 0
    // index of left child is 2*i+1 i.e. 1
    // index of the right child is 2*i+2 i.e. 2
    queue<std::pair<Node*, int>> q; // Node and index of this node in a complete binary tree.
    q.push({root, 0});
    int maxwidth = 0;

    while(!q.empty()) {
        int startIdx = q.front().second;
        int lastIdx = q.back().second;

        maxwidth = std::max(maxwidth, (lastIdx-startIdx+1));
        int currLevelSize = q.size();
        for(int i = 0; i < currLevelSize; ++i) {
            Node* node = q.front().first;
            int idx = q.front().second;
            q.pop();

            if(node->left) {
                q.push({node->left, 2*idx+1});
            }
            if(node->right) {
                q.push({node->right, 2*idx+2});
            }
        }
    }
    return maxwidth;
}

Node* buildBST() {
    Node* root = new Node(6);
    root->left = new Node(2);
    root->right = new Node(8);
    root->left->left = new Node(0);
    root->left->right = new Node(4);
    root->right->left = new Node(7);
    root->right->right = new Node(9);
    root->left->right->left = new Node(3);
    root->left->right->right = new Node(5);
    return root;
}

int main() {
    Node* root = buildBST();
    cout << maxWidth(root) << endl;
    
    return 0;
}