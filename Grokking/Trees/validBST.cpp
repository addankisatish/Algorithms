// Pass Down a Valid Range

// Each recursive call carries the valid range (lower, upper) that the current node's 
// value must fall within, based on all its ancestors so far.

#include <climits>
#include <vector>

struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
};

bool isValidBSTHelper(TreeNode* node, long long lower, long long upper) {
    if (!node) return true; // empty tree/subtree is valid

    if (node->val <= lower || node->val >= upper) {
        return false; // violates the range imposed by an ancestor
    }

    return isValidBSTHelper(node->left, lower, node->val) &&   // left subtree: everything < node->val
           isValidBSTHelper(node->right, node->val, upper);    // right subtree: everything > node->val
}

bool isValidBST(TreeNode* root) {
    return isValidBSTHelper(root, LLONG_MIN, LLONG_MAX);
}