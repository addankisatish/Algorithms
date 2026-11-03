// Problem: Given n items, each with a weight[i] and value[i], and a knapsack of capacity W, 
// choose a subset of items (each usable at most once — the "0/1" part) to maximize total value 
// without exceeding W total weight.

// Recurrence: at each item, skip it or take it (if it fits):
// f(idx, W) = max( f(idx-1, W), value[idx] + f(idx-1, W - weight[idx]) [only if weight[idx] <= W] )
// Base case: f(0, W) = value[0] if weight[0] <= W, else 0.

#include <bits/stdc++.h>
using namespace std;

// ---------- 1. Recursion ----------
int solveRec(int idx, int W, vector<int>& weight, vector<int>& value) {
    if (idx == 0) {
        return (weight[0] <= W) ? value[0] : 0;
    }
    int notTake = solveRec(idx - 1, W, weight, value);
    int take = 0;
    if (weight[idx] <= W) {
        take = value[idx] + solveRec(idx - 1, W - weight[idx], weight, value);
    }
    return max(notTake, take);
}
int knapsackRecursive(vector<int>& weight, vector<int>& value, int W) {
    int n = weight.size();
    return solveRec(n - 1, W, weight, value);
}

// ---------- 2. Memoization (top-down) ----------
int solveMemo(int idx, int W, vector<int>& weight, vector<int>& value, vector<vector<int>>& dp) {
    if (idx == 0) {
        return (weight[0] <= W) ? value[0] : 0;
    }
    if (dp[idx][W] != -1) return dp[idx][W];

    int notTake = solveMemo(idx - 1, W, weight, value, dp);
    int take = 0;
    if (weight[idx] <= W) {
        take = value[idx] + solveMemo(idx - 1, W - weight[idx], weight, value, dp);
    }
    return dp[idx][W] = max(notTake, take);
}
int knapsackMemo(vector<int>& weight, vector<int>& value, int W) {
    int n = weight.size();
    vector<vector<int>> dp(n, vector<int>(W + 1, -1));   // idx: 0..n-1, W: 0..capacity
    return solveMemo(n - 1, W, weight, value, dp);
}

// ---------- 3. Tabulation (bottom-up) ----------
int knapsackTabulation(vector<int>& weight, vector<int>& value, int W) {
    int n = weight.size();
    vector<vector<int>> dp(n, vector<int>(W + 1, 0));

    for (int w = weight[0]; w <= W; w++) dp[0][w] = value[0];

    for (int idx = 1; idx < n; idx++) {
        for (int w = 0; w <= W; w++) {
            int notTake = dp[idx - 1][w];
            int take = (weight[idx] <= w) ? value[idx] + dp[idx - 1][w - weight[idx]] : 0;
            dp[idx][w] = max(notTake, take);
        }
    }
    return dp[n - 1][W];
}

// ---------- 4. Space-optimized (only need the previous row) ----------
int knapsackOptimized(vector<int>& weight, vector<int>& value, int W) {
    int n = weight.size();
    vector<int> prev(W + 1, 0);
    for (int w = weight[0]; w <= W; w++) prev[w] = value[0];

    for (int idx = 1; idx < n; idx++) {
        vector<int> cur(W + 1, 0);
        for (int w = 0; w <= W; w++) {
            int notTake = prev[w];
            int take = (weight[idx] <= w) ? value[idx] + prev[w - weight[idx]] : 0;
            cur[w] = max(notTake, take);
        }
        prev = cur;
    }
    return prev[W];
}

// even more optimized
int knapsack(vector<int> &weight, vector<int> &value, int n, int W) {
    vector<int> dp(W + 1, 0);

    for (int w = weight[0]; w <= W; w++)
        dp[w] = value[0];

    for (int i = 1; i < n; i++) {
        for (int w = W; w >= weight[i]; w--) {
            dp[w] = max(dp[w], value[i] + dp[w - weight[i]]);
        }
    }
    return dp[W];
}

int main() {
    vector<int> weight = {1, 3, 4, 5};
    vector<int> value  = {1, 4, 5, 7};
    int W = 7;

    auto wt1=weight, wt2=weight, wt3=weight, wt4=weight;
    auto val1=value, val2=value, val3=value, val4=value;

    cout << "weight = [1,3,4,5], value = [1,4,5,7], W = " << W << endl;
    cout << "Recursive:        " << knapsackRecursive(wt1, val1, W) << endl;
    cout << "Memoization:      " << knapsackMemo(wt2, val2, W) << endl;
    cout << "Tabulation:       " << knapsackTabulation(wt3, val3, W) << endl;
    cout << "Space-optimized:  " << knapsackOptimized(wt4, val4, W) << endl;

    return 0;
}