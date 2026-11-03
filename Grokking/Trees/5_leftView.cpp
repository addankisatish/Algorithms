#include <iostream>
#include <queue>
using namespace std;

struct Node {
    int data;
    Node* left;
    Node* right;

    Node(int value)
        : data(value), left(nullptr), right(nullptr) {}
};

void leftView(Node* root)
{
    if (root == nullptr)
        return;

    queue<Node*> q;
    q.push(root);

    while (!q.empty()) {

        int levelSize = q.size();

        for (int i = 0; i < levelSize; ++i) {

            Node* current = q.front();
            q.pop();

            // First node at this level
            if (i == 0)
                cout << current->data << " ";

            // Important: insert left before right
            if (current->left)
                q.push(current->left);

            if (current->right)
                q.push(current->right);
        }
    }

    cout << '\n';
}

int main()
{
    /*
              1
             / \
            2   3
             \   \
              4   5
               \
                6

        Left View: 1 2 4 6
    */

    Node* root = new Node(1);

    root->left = new Node(2);
    root->right = new Node(3);

    root->left->right = new Node(4);
    root->right->right = new Node(5);

    root->left->right->right = new Node(6);

    cout << "Left View: ";
    leftView(root);

    return 0;
}