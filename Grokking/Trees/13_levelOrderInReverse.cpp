// Print the level order traversal of a binary tree in REVERSE order
// (bottom level first, root's level last).
// e.g. for a tree with levels [1] [2,3] [4,5,6,7], output:
//   4 5 6 7
//   2 3
//   1

#include <iostream>
#include <queue>
#include <stack>
#include <vector>
using namespace std;

struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;
    TreeNode(int v) : val(v), left(nullptr), right(nullptr) {}
};

void reverseLevelOrder(TreeNode* root) {
    if (!root) return;

    queue<TreeNode*> q;
    stack<vector<int>> levels;   // stack of levels, so we can pop in reverse
    q.push(root);

    while (!q.empty()) {
        int levelSize = q.size();
        vector<int> currentLevel;

        for (int i = 0; i < levelSize; i++) {
            TreeNode* node = q.front();
            q.pop();
            currentLevel.push_back(node->val);

            if (node->left)  q.push(node->left);
            if (node->right) q.push(node->right);
        }

        levels.push(currentLevel);   // push this level's values onto the stack
    }

    // Pop levels off the stack -> naturally comes out bottom-to-top
    while (!levels.empty()) {
        for (int val : levels.top())
            cout << val << " ";
        cout << "\n";
        levels.pop();
    }
}

TreeNode* buildSample() {
    //        1
    //       / \
    //      2   3
    //     / \   \
    //    4   5   6
    //            /
    //           7
    TreeNode* root = new TreeNode(1);
    root->left = new TreeNode(2);
    root->right = new TreeNode(3);
    root->left->left = new TreeNode(4);
    root->left->right = new TreeNode(5);
    root->right->right = new TreeNode(6);
    root->right->right->left = new TreeNode(7);
    return root;
}

void freeTree(TreeNode* node) {
    if (!node) return;
    freeTree(node->left);
    freeTree(node->right);
    delete node;
}

int main() {
    TreeNode* root = buildSample();
    cout << "Level order (reversed):\n";
    reverseLevelOrder(root);
    // Expected output:
    // 4 5 7
    // 2 3
    // 1
    // (note: 6 has no value of its own on its row except through 7's presence below it;
    //  actual level 2 here is {4,5,6}, level containing 7 is level 3)
    freeTree(root);
    return 0;
}