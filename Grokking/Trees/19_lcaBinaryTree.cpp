#include <iostream>
#include <vector>
#include <queue>
#include <memory>
#include <string>

struct TreeNode {
    int val;
    TreeNode *left = nullptr, *right = nullptr;
    explicit TreeNode(int v) : val(v) {}
};

// Classic LCA; assumes both p and q are in the tree. O(n) time, O(h) stack.
TreeNode* lowestCommonAncestor(TreeNode* root, TreeNode* p, TreeNode* q) {
    if (!root || root == p || root == q) return root;
    TreeNode* left  = lowestCommonAncestor(root->left,  p, q);
    TreeNode* right = lowestCommonAncestor(root->right, p, q);
    if (left && right) return root;   // p and q are on different sides
    return left ? left : right;       // both on one side, or not found
}