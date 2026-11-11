#include <iostream>
#include <vector>
using namespace std;

// ---------- 1. Recursion ----------
int solveRec(int idx, vector<int>& heights, int k) {
    if (idx == 0) return 0;

    int minCost = INT_MAX;
    for(int i = 1; i <= k; ++i) {
        if(idx-i >= 0) {
            int cost = solveRec(idx-i, heights, k) + abs(heights[idx] - heights[idx-i]);
            minCost = min(minCost, cost);
        }
    }
    return minCost;
}

int frogJumpRecursive(vector<int>& heights, int k) {
    int n = heights.size();
    return solveRec(n - 1, heights, k);
}

// ---------- 2. Memoization (top-down) ----------
int solveMemo(int idx, vector<int>& heights, int k, vector<int>& dp) {
    if (idx == 0) return 0;
    if (dp[idx] != -1) return dp[idx];

    int minCost = INT_MAX;
    for (int j = 1; j <= k; j++) {
        if (idx - j >= 0) {
            int cost = solveMemo(idx - j, heights, k, dp) + abs(heights[idx] - heights[idx - j]);
            minCost = min(minCost, cost);
        }
    }
    return dp[idx] = minCost;
}
int frogJumpMemo(vector<int>& heights, int k) {
    int n = heights.size();
    vector<int> dp(n, -1);   // idx ranges 0..n-1, top-level call passes n-1
    return solveMemo(n - 1, heights, k, dp);
}

// ---------- 3. Tabulation (bottom-up) ----------
int frogJumpTabulation(vector<int>& heights, int k) {
    int n = heights.size();
    vector<int> dp(n, 0);
    dp[0] = 0;

    for (int idx = 1; idx < n; idx++) {
        int minCost = INT_MAX;
        for (int j = 1; j <= k; j++) {
            if (idx - j >= 0) {
                int cost = dp[idx - j] + abs(heights[idx] - heights[idx - j]);
                minCost = min(minCost, cost);
            }
        }
        dp[idx] = minCost;
    }

    return dp[n - 1];
}

int main() {
    vector<int> heights = {10, 30, 40, 50, 20};
    int k = 3;

    vector<int> h1 = heights, h2 = heights, h3 = heights;

    cout << "heights = [";
    for (size_t i = 0; i < heights.size(); i++) cout << heights[i] << (i + 1 < heights.size() ? "," : "");
    cout << "], k = " << k << endl;

    cout << "Recursive:   " << frogJumpRecursive(h1, k) << endl;
    cout << "Memoization: " << frogJumpMemo(h2, k) << endl;
    cout << "Tabulation:  " << frogJumpTabulation(h3, k) << endl;

    return 0;
}

