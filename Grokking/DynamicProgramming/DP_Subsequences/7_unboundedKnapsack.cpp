#include <bits/stdc++.h>
using namespace std;

// ---------- 1. Recursion ----------
int solveRec(int idx, int W, vector<int>& weight, vector<int>& value) {
    if (idx == 0) {
        return (W / weight[0]) * value[0];
    }
    int notTake = solveRec(idx - 1, W, weight, value);
    int take = 0;
    if (weight[idx] <= W) {
        take = value[idx] + solveRec(idx, W - weight[idx], weight, value);  // same idx
    }
    return max(notTake, take);
}
int knapsackUnboundedRecursive(vector<int>& weight, vector<int>& value, int W) {
    int n = weight.size();
    return solveRec(n - 1, W, weight, value);
}

// ---------- 2. Memoization (top-down) ----------
int solveMemo(int idx, int W, vector<int>& weight, vector<int>& value, vector<vector<int>>& dp) {
    if (idx == 0) {
        return (W / weight[0]) * value[0];
    }
    if (dp[idx][W] != -1) return dp[idx][W];

    int notTake = solveMemo(idx - 1, W, weight, value, dp);
    int take = 0;
    if (weight[idx] <= W) {
        take = value[idx] + solveMemo(idx, W - weight[idx], weight, value, dp);
    }
    return dp[idx][W] = max(notTake, take);
}
int knapsackUnboundedMemo(vector<int>& weight, vector<int>& value, int W) {
    int n = weight.size();
    vector<vector<int>> dp(n, vector<int>(W + 1, -1));
    return solveMemo(n - 1, W, weight, value, dp);
}

// ---------- 3. Tabulation (bottom-up, 2D) ----------
int knapsackUnboundedTabulation(vector<int>& weight, vector<int>& value, int W) {
    int n = weight.size();
    vector<vector<int>> dp(n, vector<int>(W + 1, 0));

    for (int w = 0; w <= W; w++) dp[0][w] = (w / weight[0]) * value[0];

    for (int idx = 1; idx < n; idx++) {
        for (int w = 0; w <= W; w++) {
            int notTake = dp[idx - 1][w];
            int take = (weight[idx] <= w) ? value[idx] + dp[idx][w - weight[idx]] : 0;  // same row
            dp[idx][w] = max(notTake, take);
        }
    }
    return dp[n - 1][W];
}

// ---------- 4. Space-optimized: single 1D array, FORWARD pass ----------
int knapsackUnboundedOptimized(vector<int>& weight, vector<int>& value, int W) {
    int n = weight.size();
    vector<int> dp(W + 1, 0);

    for (int idx = 0; idx < n; idx++) {
        for (int w = weight[idx]; w <= W; w++) {
            dp[w] = max(dp[w], value[idx] + dp[w - weight[idx]]);
        }
    }
    return dp[W];
}

int main() {
    vector<int> weight = {1, 3, 4, 5};
    vector<int> value  = {1, 4, 5, 7};
    int W = 8;

    auto wt1=weight, wt2=weight, wt3=weight, wt4=weight;
    auto val1=value, val2=value, val3=value, val4=value;

    cout << "weight = [1,3,4,5], value = [1,4,5,7], W = " << W << endl;
    cout << "Recursive:        " << knapsackUnboundedRecursive(wt1, val1, W) << endl;
    cout << "Memoization:      " << knapsackUnboundedMemo(wt2, val2, W) << endl;
    cout << "Tabulation:       " << knapsackUnboundedTabulation(wt3, val3, W) << endl;
    cout << "Space-optimized:  " << knapsackUnboundedOptimized(wt4, val4, W) << endl;

    return 0;
}