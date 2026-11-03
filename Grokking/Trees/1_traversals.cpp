#include <iostream>
#include <vector>
using namespace std;

struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
};

void inorderRec(TreeNode* root, vector<int>& result) {
    if (!root) return;
    inorderRec(root->left, result);
    result.push_back(root->val);   // visit AFTER left, BEFORE right
    inorderRec(root->right, result);
}

void preorderRec(TreeNode* root, vector<int>& result) {
    if (!root) return;
    result.push_back(root->val);   // visit FIRST
    preorderRec(root->left, result);
    preorderRec(root->right, result);
}

void postorderRec(TreeNode* root, vector<int>& result) {
    if (!root) return;
    postorderRec(root->left, result);
    postorderRec(root->right, result);
    result.push_back(root->val);   // visit LAST
}