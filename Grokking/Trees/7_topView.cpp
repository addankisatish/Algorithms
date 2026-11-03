#include <iostream>
#include <map>
#include <queue>
using namespace std;

struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
};

void topView(TreeNode* root) {
    if(root == nullptr) {
        return;
    }
    queue<std::pair<TreeNode*, int>> q; // {Node, Horizontal distance}
    q.push({root, 0});

    map<int, int> m; // {Horizontal distance, node value}

    while(!q.empty()) {
        TreeNode* node = q.front().first;
        int hd = q.front().second;
        q.pop();

        // find if there already any node with same horizontal distance in map.
        if(m.find(hd) == m.end()) {
            m[hd] = node->val;
        }

        if(node->left) {
            q.push({node->left, hd-1});
        }
        if(node->right) {
            q.push({node->right, hd+1});
        }
    }
    for(auto elem: m) {
        cout << elem.second << " ";
    }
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
    topView(root);
    
    return 0;
}