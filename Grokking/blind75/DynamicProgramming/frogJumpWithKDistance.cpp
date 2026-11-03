#include <iostream>
#include <vector>
using namespace std;

int solveRec(int idx, vector<int>& heights, int k) {
    if (idx == 0) return 0;  // already at the start, no cost

    int minCost = INT_MAX;
    for (int j = 1; j <= k; j++) {
        if (idx - j >= 0) {
            int cost = solveRec(idx - j, heights, k) + abs(heights[idx] - heights[idx - j]);
            minCost = min(minCost, cost);
        }
    }
    return minCost;
}

int frogJumpRecursive(vector<int>& heights, int k) {
    int n = heights.size();
    return solveRec(n - 1, heights, k);
}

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
    vector<int> dp(n, -1);
    return solveMemo(n - 1, heights, k, dp);
}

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