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

void rightView(Node* root)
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

            if (current->right)
                q.push(current->right);

            if (current->left)
                q.push(current->left);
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

        Right View: 1 3 5 6
    */

    Node* root = new Node(1);

    root->left = new Node(2);
    root->right = new Node(3);

    root->left->right = new Node(4);
    root->right->right = new Node(5);

    root->left->right->right = new Node(6);

    cout << "Right View: ";
    rightView(root);

    return 0;
}