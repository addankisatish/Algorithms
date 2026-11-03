#include <vector>

struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
};

TreeNode* searchBST(TreeNode* root, int target) {
    if (!root || root->val == target) {
        return root;
    }
    return target < root->val ? searchBST(root->left, target) : searchBST(root->right, target);
}

TreeNode* insertIntoBST(TreeNode* root, int val) {
    if (!root) { 
        return new TreeNode(val); // found the spot -- create a new leaf
    }

    if (val < root->val) {
        root->left = insertIntoBST(root->left, val);
    } else {
        root->right = insertIntoBST(root->right, val);
    }

    return root; // return root so parent's pointer gets correctly reassigned
}

// Delete — The Trickiest of the Three

// Three cases when deleting a node:

// Leaf node (no children) — just remove it.
// One child — replace the node with its single child.
// Two children — this is the tricky one. 
// You cannot just delete it (would orphan both subtrees). Instead, find either:
// the inorder successor (smallest value in the right subtree), or
// the inorder predecessor (largest value in the left subtree),
// copy that value into the current node, then recursively delete the successor/predecessor 
// from its original location (which is guaranteed to be a simpler case — at most one child).

TreeNode* findMin(TreeNode* node) {
    while (node->left != nullptr) {
        node = node->left;
    }
    return node;
}

TreeNode* deleteNode(TreeNode* root, int key) {
    if (!root) return nullptr;

    if (key < root->val) {
        root->left = deleteNode(root->left, key);
    } else if (key > root->val) {
        root->right = deleteNode(root->right, key);
    } else {
        // Found the node to delete
        if (!root->left && !root->right) {
            // Case 1: leaf node
            delete root;
            return nullptr;
        } else if (!root->left) {
            // Case 2: only right child
            TreeNode* temp = root->right;
            delete root;
            return temp;
        } else if (!root->right) {
            // Case 2: only left child
            TreeNode* temp = root->left;
            delete root;
            return temp;
        } else {
            // Case 3: two children -- find inorder successor (min of right subtree)
            TreeNode* successor = findMin(root->right);
            root->val = successor->val;              // copy value up
            root->right = deleteNode(root->right, successor->val); // remove the duplicate
        }
    }
    return root;
}