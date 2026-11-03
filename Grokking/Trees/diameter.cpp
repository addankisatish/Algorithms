#include <iostream>

struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
};

int height(TreeNode* root) {
    if(root == nullptr) {
        return 0;
    }
    int leftHt = height(root->left);
    int rightHt = height(root->right);

    return std::max(leftHt, rightHt) + 1;
}

int diameter(TreeNode* root) {
    if(root ==  nullptr) {
        return 0;
    }
    int leftDiam = diameter(root->left);
    int rightDiam = diameter(root->right);
    int currDiam = height(root->left) + height(root->right);

    return std::max(currDiam, std::max(rightDiam, leftDiam));
}

int main()
{
    /*
              1
             / \
            2   3
           / \
          4   5
         /     \
        6       7

    Longest path:

        6 -> 4 -> 2 -> 5 -> 7

    Diameter = 4 edges
    */

    TreeNode* root = new TreeNode(1);

    root->left = new TreeNode(2);
    root->right = new TreeNode(3);

    root->left->left = new TreeNode(4);
    root->left->right = new TreeNode(5);

    root->left->left->left = new TreeNode(6);
    root->left->right->right = new TreeNode(7);

    std::cout << "Diameter = " << diameter(root) << '\n';

    return 0;
}