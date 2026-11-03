#include <iostream>
#include <vector>
#include <queue>
using namespace std;

struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;

    TreeNode(int value) : val(value), left(nullptr), right(nullptr) {}
};

vector<vector<int>> zigzagLevelOrder(TreeNode* root) {
    vector<vector<int>> result;
    if (!root) return result;

    queue<TreeNode*> q;
    q.push(root);
    bool leftToRight = true;

    while (!q.empty()) {
        int levelSize = q.size();
        vector<int> currentLevel(levelSize);

        for (int i = 0; i < levelSize; i++) {
            TreeNode* node = q.front();
            q.pop();

            // Place directly into correct position based on direction --
            // avoids a separate reverse() call at the end
            int index = leftToRight ? i : (levelSize - 1 - i);
            currentLevel[index] = node->val;

            if (node->left)  q.push(node->left);
            if (node->right) q.push(node->right);
        }

        result.push_back(currentLevel);
        leftToRight = !leftToRight;
    }
    return result;
}

int main() {
 
    TreeNode* root = new TreeNode(20);

    root->left = new TreeNode(8);
    root->right = new TreeNode(22);

    root->left->left = new TreeNode(5);
    root->left->right = new TreeNode(3);

    root->right->right = new TreeNode(25);

    root->left->right->left = new TreeNode(10);
    root->left->right->right = new TreeNode(14);

    cout << "zig-zag tree traversal: ";
    vector<vector<int>> result = zigzagLevelOrder(root);
    for(auto elem: result) {
        for(auto val: elem) {
            cout << val << " ";
        }
        cout << endl;
    }

    return 0;
}