// A frog starts at step 0 of an array heights and wants to reach the last step. 
// From step i it can jump to i+1 or i+2 (fixed — this is the classic intro version. 
// Cost of a jump is abs(heights[i] - heights[j]). Minimize total cost.

// Recurrence: f(idx) = min(f(idx-1) + |h[idx]-h[idx-1]|, f(idx-2) + |h[idx]-h[idx-2]|), 
// with f(0) = 0.

#include <iostream>
#include <vector>
using namespace std;

// ---------- 1. Recursion ----------
int solveRec(int idx, vector<int>& heights) {
    if (idx == 0) return 0;

    int oneStep = solveRec(idx - 1, heights) + abs(heights[idx] - heights[idx - 1]);
    int twoStep = INT_MAX;
    if (idx > 1) {
        twoStep = solveRec(idx - 2, heights) + abs(heights[idx] - heights[idx - 2]);
    }
    return min(oneStep, twoStep);
}
int frogJumpRecursive(vector<int>& heights) {
    int n = heights.size();
    return solveRec(n - 1, heights);
}

// ---------- 2. Memoization (top-down) ----------
int solveMemo(int idx, vector<int>& heights, vector<int>& dp) {
    if (idx == 0) return 0;
    if (dp[idx] != -1) return dp[idx];

    int oneStep = solveMemo(idx - 1, heights, dp) + abs(heights[idx] - heights[idx - 1]);
    int twoStep = INT_MAX;
    if (idx > 1) {
        twoStep = solveMemo(idx - 2, heights, dp) + abs(heights[idx] - heights[idx - 2]);
    }
    return dp[idx] = min(oneStep, twoStep);
}
int frogJumpMemo(vector<int>& heights) {
    int n = heights.size();
    vector<int> dp(n, -1);
    return solveMemo(n - 1, heights, dp);
}

// ---------- 3. Tabulation (bottom-up) ----------
int frogJumpTabulation(vector<int>& heights) {
    int n = heights.size();
    vector<int> dp(n, 0);
    dp[0] = 0;

    for (int idx = 1; idx < n; idx++) {
        int oneStep = dp[idx - 1] + abs(heights[idx] - heights[idx - 1]);
        int twoStep = INT_MAX;
        if (idx > 1) {
            twoStep = dp[idx - 2] + abs(heights[idx] - heights[idx - 2]);
        }
        dp[idx] = min(oneStep, twoStep);
    }

    return dp[n - 1];
}

// ---------- 4. Space-optimized O(1) ----------
int frogJumpOptimized(vector<int>& heights) {
    int n = heights.size();
    int prev2 = 0, prev1 = 0;   // dp[idx-2], dp[idx-1]

    for (int idx = 1; idx < n; idx++) {
        int oneStep = prev1 + abs(heights[idx] - heights[idx - 1]);
        int twoStep = INT_MAX;
        if (idx > 1) {
            twoStep = prev2 + abs(heights[idx] - heights[idx - 2]);
        }
        int cur = min(oneStep, twoStep);
        prev2 = prev1;
        prev1 = cur;
    }

    return prev1;
}

int main() {
    vector<int> heights = {10, 20, 30, 10};

    vector<int> h1 = heights, h2 = heights, h3 = heights, h4 = heights;

    cout << "heights = [";
    for (size_t i = 0; i < heights.size(); i++) cout << heights[i] << (i + 1 < heights.size() ? "," : "");
    cout << "]" << endl;

    cout << "Recursive:        " << frogJumpRecursive(h1) << endl;
    cout << "Memoization:      " << frogJumpMemo(h2) << endl;
    cout << "Tabulation:       " << frogJumpTabulation(h3) << endl;
    cout << "Space-optimized:  " << frogJumpOptimized(h4) << endl;

    return 0;
}

