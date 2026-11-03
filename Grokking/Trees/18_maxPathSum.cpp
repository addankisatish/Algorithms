#include <climits>
#include <iostream>
using namespace std;

struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode *right;

    TreeNode(int value): val(value), left(nullptr), right(nullptr) {} 
};

int maxPathSumHelper(TreeNode* node, int& globalMax) {
    if (!node) return 0;

    // Recursively get max downward path sum from each child;
    // clamp negative contributions to 0 (skip that branch entirely if it hurts)
    int leftGain = max(maxPathSumHelper(node->left, globalMax), 0);
    int rightGain = max(maxPathSumHelper(node->right, globalMax), 0);

    // Best path THROUGH this node, using both children -- candidate for global answer,
    // but cannot be returned upward since a parent can only extend ONE side
    int pathThroughNode = node->val + leftGain + rightGain;
    globalMax = max(globalMax, pathThroughNode);

    // What we actually return: best path EXTENDING from this node in one direction only
    return node->val + max(leftGain, rightGain);
}

int maxPathSum(TreeNode* root) {
    int globalMax = INT_MIN; // must handle all-negative trees correctly
    maxPathSumHelper(root, globalMax);
    return globalMax;
}

/************************
 
       -10
      /  \
     9    20
         /  \
        15    7
        
    
    maxGain is called recursively, bottom-up (post-order: left, right, then process node).

    maxGain(15) — leaf node:
    
    leftGain  = max(maxGain(nullptr), 0) = max(0, 0) = 0
    rightGain = max(maxGain(nullptr), 0) = max(0, 0) = 0
    priceNewPath = 15 + 0 + 0 = 15
    maxSum = max(INT_MIN, 15) = 15
    returns: 15 + max(0, 0) = 15   
    
    maxGain(7) — leaf node:

    leftGain = 0, rightGain = 0
    priceNewPath = 7 + 0 + 0 = 7
    maxSum = max(15, 7) = 15   (unchanged)
    returns: 7 + max(0,0) = 7

    maxGain(20) — now has both children's results:

    leftGain  = max(maxGain(15), 0) = max(15, 0) = 15
    rightGain = max(maxGain(7), 0)  = max(7, 0)  = 7
    priceNewPath = 20 + 15 + 7 = 42      <- this is the "peak" path: 15 -> 20 -> 7
    maxSum = max(15, 42) = 42
    returns: 20 + max(15, 7) = 20 + 15 = 35   (only the BETTER single branch, not both)

    maxGain(9) — leaf node:

    leftGain = 0, rightGain = 0
    priceNewPath = 9 + 0 + 0 = 9
    maxSum = max(42, 9) = 42   (unchanged)
    returns: 9 + max(0,0) = 9

    maxGain(-10) — root, now has both children's results:
    
    leftGain  = max(maxGain(9), 0)  = max(9, 0)  = 9
    rightGain = max(maxGain(20), 0) = max(35, 0) = 35   (this is 20's RETURN value, 35 -- not 42!)
    priceNewPath = -10 + 9 + 35 = 34
    maxSum = max(42, 34) = 42   (unchanged -- 34 is worse than what we already found)
    returns: -10 + max(9, 35) = -10 + 35 = 25   (irrelevant now, nothing above root)

    Final answer: maxSum = 42 — the path 15 → 20 → 7, which never touches the root at all.
 */