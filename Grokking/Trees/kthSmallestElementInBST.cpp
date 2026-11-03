#include <iostream>
#include <stack>
using namespace std;

struct Node {
    int data;
    Node* left;
    Node* right;

    Node(int value)
        : data(value), left(nullptr), right(nullptr) {}
};

bool kthSmallestHelper(Node* root, int& k, int& result)
{
    if (root == nullptr)
        return false;

    // 1. Visit left subtree
    if (kthSmallestHelper(root->left, k, result))
        return true;

    // 2. Visit current node
    k--;

    if (k == 0) {
        result = root->data;
        return true;
    }

    // 3. Visit right subtree
    return kthSmallestHelper(root->right, k, result);
}

int kthSmallest(Node* root, int k)
{
    int result = -1;

    if (kthSmallestHelper(root, k, result))
        return result;

    // k is larger than number of nodes
    return -1;
}

// Iterative — lets you stop the instant you find the answer, no need to finish the traversal
int kthSmallestIter(Node* root, int k) {
    stack<Node*> st;
    Node* curr = root;

    while (curr != nullptr || !st.empty()) {
        while (curr != nullptr) {
            st.push(curr);
            curr = curr->left;
        }

        curr = st.top();
        st.pop();

        k--;
        if (k == 0) {
            return curr->data; // found the kth smallest -- stop immediately
        }

        curr = curr->right;
    }

    return -1; // k was out of bounds (larger than tree size)
}

int main()
{
    /*
               5
              / \
             3   7
            / \ / \
           2  4 6  8
          /
         1

        Inorder:
        1 2 3 4 5 6 7 8
    */

    Node* root = new Node(5);

    root->left = new Node(3);
    root->right = new Node(7);

    root->left->left = new Node(2);
    root->left->right = new Node(4);

    root->right->left = new Node(6);
    root->right->right = new Node(8);

    root->left->left->left = new Node(1);

    int k = 3;

    cout << k << "rd smallest element = "
         << kthSmallest(root, k) << '\n';

    cout << k << "rd smallest element iterative = " << kthSmallestIter(root, k) << '\n';

    return 0;
}