#include <iostream>
using namespace std;

struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
};

// Iterative — preferred for BST since no need for recursion at all
TreeNode* lowestCommonAncestorBST(TreeNode* root, TreeNode* p, TreeNode* q) {
    TreeNode* curr = root;
    while(curr != nullptr) {
        // Suppose are less than the root.
        if(p->val < curr->val && q->val < curr->val) {
            curr = curr->left;
        } else if (p->val > curr->val && q->val > curr->val) {
            curr = curr->right;
        } else {
            return curr;
        }
    }
    return nullptr;
}

TreeNode* lowestCommonAncestor(TreeNode* root, TreeNode* p, TreeNode* q) {
    if (root == nullptr) {
        return root;
    }

    if (root == p || root == q) {
        return root; // base case: hit nullptr, or found one of the targets
    }

    TreeNode* leftResult = lowestCommonAncestor(root->left, p, q);
    TreeNode* rightResult = lowestCommonAncestor(root->right, p, q);

    if (leftResult && rightResult) {
        // p and q were found in DIFFERENT subtrees -> current node is the LCA
        return root;
    }

    // Otherwise, propagate whichever side found something (or nullptr if neither did)
    return leftResult ? leftResult : rightResult;
}

TreeNode* buildBST() {
    TreeNode* root = new TreeNode(6);
    root->left = new TreeNode(2);
    root->right = new TreeNode(8);
    root->left->left = new TreeNode(0);
    root->left->right = new TreeNode(4);
    root->right->left = new TreeNode(7);
    root->right->right = new TreeNode(9);
    root->left->right->left = new TreeNode(3);
    root->left->right->right = new TreeNode(5);
    return root;
}

int main() {
    TreeNode* root = buildBST();

    TreeNode* p = root->left;              // node 2
    TreeNode* q = root->left->right;       // node 4
    cout << "LCA(2, 4) = " << lowestCommonAncestorBST(root, p, q)->val << endl; // 2

    TreeNode* p2 = root->left->right->left;  // node 3
    TreeNode* q2 = root->left->right->right; // node 5
    cout << "LCA(3, 5) = " << lowestCommonAncestorBST(root, p2, q2)->val << endl; // 4

    // General tree version works too, without relying on BST ordering
    cout << "LCA general(3, 5) = " << lowestCommonAncestor(root, p2, q2)->val << endl; // 4

    return 0;
}