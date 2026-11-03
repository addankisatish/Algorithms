#include <iostream>
#include <vector>
#include <stack>
using namespace std;

struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
};

// Iterative preorder — straightforward: push right child before left,

// so left gets popped (processed) first
vector<int> preorderIter(TreeNode* root) {
    vector<int> result;
    if (!root) return result;

    stack<TreeNode*> st;
    st.push(root);

    while (!st.empty()) {
        TreeNode* node = st.top();
        st.pop();
        result.push_back(node->val);

        if (node->right) st.push(node->right); // push right FIRST
        if (node->left)  st.push(node->left);  // so left is popped first
    }
    return result;
}

// Iterative inorder — trickier: need to go all the way left first,
// then process, then move right
vector<int> inorderIter(TreeNode* root) {
    vector<int> result;
    stack<TreeNode*> st;
    TreeNode* curr = root;

    while (curr != nullptr || !st.empty()) {
        // Go as far left as possible, pushing each node along the way
        while (curr != nullptr) {
            st.push(curr);
            curr = curr->left;
        }
        // Backtrack: process the node, then explore its right subtree
        curr = st.top();
        st.pop();
        result.push_back(curr->val);
        curr = curr->right;
    }
    return result;
}

// Iterative postorder — the trickiest one. Two common approaches:

// Approach A: two stacks (easiest to reason about)
vector<int> postorderIterTwoStacks(TreeNode* root) {
    vector<int> result;
    if (!root) return result;

    stack<TreeNode*> st1, st2;
    st1.push(root);

    while (!st1.empty()) {
        TreeNode* node = st1.top();
        st1.pop();
        st2.push(node); // st2 accumulates in reverse postorder

        if (node->left)  st1.push(node->left);
        if (node->right) st1.push(node->right);
    }

    while (!st2.empty()) {
        result.push_back(st2.top()->val);
        st2.pop();
    }
    return result;
}