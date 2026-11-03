// Find all root-to-leaf paths in a binary tree.
// A leaf is a node with no children. Each path is the sequence of
// values from root down to that leaf.

#include <iostream>
#include <vector>
#include <string>
using namespace std;

struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;
    TreeNode(int v) : val(v), left(nullptr), right(nullptr) {}
};

void findPaths(TreeNode* node, vector<int>& currentPath, vector<vector<int>>& allPaths) {
    if (!node) return;

    currentPath.push_back(node->val);   // add this node to the path

    if (!node->left && !node->right) {
        // leaf reached -- current path is complete, save a copy
        allPaths.push_back(currentPath);
    } else {
        findPaths(node->left, currentPath, allPaths);
        findPaths(node->right, currentPath, allPaths);
    }

    currentPath.pop_back();   // backtrack: remove this node before returning
                               // to the caller, so siblings don't see it
}

vector<vector<int>> rootToLeafPaths(TreeNode* root) {
    vector<vector<int>> allPaths;
    vector<int> currentPath;
    findPaths(root, currentPath, allPaths);
    return allPaths;
}

// Bonus: same idea, but building "1->2->5" style strings directly
void findPathsAsStrings(TreeNode* node, string path, vector<string>& result) {
    if (!node) return;

    path += (path.empty() ? "" : "->") + to_string(node->val);

    if (!node->left && !node->right) {
        result.push_back(path);
    } else {
        findPathsAsStrings(node->left, path, result);
        findPathsAsStrings(node->right, path, result);
    }
    // no explicit backtrack needed here -- 'path' is passed BY VALUE,
    // so each recursive call gets its own copy automatically
}

TreeNode* buildSample() {
    //        1
    //       / \
    //      2   3
    //     / \    \
    //    4   5    6
    TreeNode* root = new TreeNode(1);
    root->left = new TreeNode(2);
    root->right = new TreeNode(3);
    root->left->left = new TreeNode(4);
    root->left->right = new TreeNode(5);
    root->right->right = new TreeNode(6);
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

    cout << "Paths as vectors:\n";
    vector<vector<int>> paths = rootToLeafPaths(root);
    for (auto& path : paths) {
        for (int i = 0; i < (int)path.size(); i++)
            cout << path[i] << (i + 1 < (int)path.size() ? " -> " : "\n");
    }
    // Expected:
    // 1 -> 2 -> 4
    // 1 -> 2 -> 5
    // 1 -> 3 -> 6

    cout << "\nPaths as strings:\n";
    vector<string> strPaths;
    findPathsAsStrings(root, "", strPaths);
    for (auto& s : strPaths) cout << s << "\n";
    // Expected:
    // 1->2->4
    // 1->2->5
    // 1->3->6

    freeTree(root);
    return 0;
}