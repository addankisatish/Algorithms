#include <iostream>
using namespace std;

struct TreeNode {
    int data;
    TreeNode* left;
    TreeNode* right;

    TreeNode(int value)
        : data(value), left(nullptr), right(nullptr) {}
};


bool hasPathSum(TreeNode* root, int targetSum) {
    if (!root) return false;

    // If it's a leaf, check if remaining sum matches exactly
    if (!root->left && !root->right) {
        return targetSum == root->data;
    }

    int remaining = targetSum - root->data;
    return hasPathSum(root->left, remaining) || hasPathSum(root->right, remaining);
}