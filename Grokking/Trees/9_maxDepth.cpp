#include <queue>
#include <vector>
using namespace std;

struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
};

int maxDepth(TreeNode* root) {
    if(root == nullptr) {
        return 0;
    }
    int lDepth = maxDepth(root->left);
    int rDepth = maxDepth(root->right);

    return 1 + max(lDepth, rDepth);
}

int maxDepthIter(TreeNode* root) {
    if(root == nullptr) {
        return 0;
    }
    queue<TreeNode*> q;
    int depth = 0;
    q.push(root);

    while(!q.empty()) {
        depth++;
        int currLevelSize = q.size();
        for(int i = 0; i < currLevelSize; ++i) {
            TreeNode* curr = q.front();
            q.pop();
            if(curr->left) {
                q.push(curr->left);
            }
            if(curr->right) {
                q.push(curr->right);
            }
        }
    }
    return depth;
}