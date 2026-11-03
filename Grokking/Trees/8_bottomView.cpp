#include <iostream>
#include <queue>
#include <map>
using namespace std;

struct Node {
    int data;
    Node* left;
    Node* right;

    Node(int value)
        : data(value), left(nullptr), right(nullptr) {}
};

void bottomView(Node* root)
{
    if (root == nullptr)
        return;

    // horizontal distance -> node value
    map<int, int> bottom;

    // {node, horizontal distance}
    queue<pair<Node*, int>> q;
    q.push({root, 0});

    while (!q.empty()) {
        Node* node = q.front().first;
        int hd = q.front().second; 
        q.pop();

        // Overwrite the previous node at this horizontal distance.
        // Since BFS processes level by level, deeper nodes replace
        // shallower nodes.
        bottom[hd] = node->data;

        if (node->left != nullptr)
            q.push({node->left, hd - 1});

        if (node->right != nullptr)
            q.push({node->right, hd + 1});
    }

    // map automatically gives horizontal distances
    // from left to right.
    for (const auto& elem : bottom)
        cout << elem.second << " ";

    cout << '\n';
}

int main() {
 
    Node* root = new Node(20);

    root->left = new Node(8);
    root->right = new Node(22);

    root->left->left = new Node(5);
    root->left->right = new Node(3);

    root->right->right = new Node(25);

    root->left->right->left = new Node(10);
    root->left->right->right = new Node(14);

    cout << "Bottom View: ";
    bottomView(root);

    return 0;
}