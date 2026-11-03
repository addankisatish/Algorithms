// Problem: given a rod of length n and a price list where price[i] is
// the price of a piece of length i+1, cut the rod into pieces (any number of cuts, any lengths) 
// to maximize total revenue.

// The reduction: this is Unbounded Knapsack wearing a disguise — you can produce as many pieces of any 
// given length as you want (as long as the total length fits), so:

// "weight" of piece idx = idx + 1 (its physical length)
// "value" of piece idx = price[idx]
// "capacity" = n (the rod's total length)

#include <bits/stdc++.h>
using namespace std;

// ---------- 1. Recursion ----------
int solveRec(int idx, int len, vector<int>& price) {
    int pieceLen = idx + 1;
    if (idx == 0) {
        return len * price[0];   // cut the whole rod into `len` pieces of length 1
    }
    int notTake = solveRec(idx - 1, len, price);
    int take = 0;
    if (pieceLen <= len) {
        take = price[idx] + solveRec(idx, len - pieceLen, price);   // same idx -- reuse allowed
    }
    return max(notTake, take);
}
int rodCuttingRecursive(vector<int>& price, int n) {
    int m = price.size();
    return solveRec(m - 1, n, price);
}

// ---------- 2. Memoization (top-down) ----------
int solveMemo(int idx, int len, vector<int>& price, vector<vector<int>>& dp) {
    int pieceLen = idx + 1;
    if (idx == 0) {
        return len * price[0];
    }
    if (dp[idx][len] != -1) return dp[idx][len];

    int notTake = solveMemo(idx - 1, len, price, dp);
    int take = 0;
    if (pieceLen <= len) {
        take = price[idx] + solveMemo(idx, len - pieceLen, price, dp);
    }
    return dp[idx][len] = max(notTake, take);
}
int rodCuttingMemo(vector<int>& price, int n) {
    int m = price.size();
    vector<vector<int>> dp(m, vector<int>(n + 1, -1));
    return solveMemo(m - 1, n, price, dp);
}

// ---------- 3. Tabulation (bottom-up, 2D) ----------
int rodCuttingTabulation(vector<int>& price, int n) {
    int m = price.size();
    vector<vector<int>> dp(m, vector<int>(n + 1, 0));

    for (int len = 0; len <= n; len++) dp[0][len] = len * price[0];

    for (int idx = 1; idx < m; idx++) {
        int pieceLen = idx + 1;
        for (int len = 0; len <= n; len++) {
            int notTake = dp[idx - 1][len];
            int take = (pieceLen <= len) ? price[idx] + dp[idx][len - pieceLen] : 0;  // same row
            dp[idx][len] = max(notTake, take);
        }
    }
    return dp[m - 1][n];
}

// ---------- 4. Space-optimized: single 1D array, FORWARD pass ----------
int rodCuttingOptimized(vector<int>& price, int n) {
    int m = price.size();
    vector<int> dp(n + 1, 0);

    for (int idx = 0; idx < m; idx++) {
        int pieceLen = idx + 1;
        for (int len = pieceLen; len <= n; len++) {
            dp[len] = max(dp[len], price[idx] + dp[len - pieceLen]);
        }
    }
    return dp[n];
}

int main() {
    vector<int> price = {1, 5, 8, 9, 10, 17, 17, 20};
    int n = 8;

    auto p1=price, p2=price, p3=price, p4=price;

    cout << "price = [1,5,8,9,10,17,17,20], n = " << n << endl;
    cout << "Recursive:        " << rodCuttingRecursive(p1, n) << endl;
    cout << "Memoization:      " << rodCuttingMemo(p2, n) << endl;
    cout << "Tabulation:       " << rodCuttingTabulation(p3, n) << endl;
    cout << "Space-optimized:  " << rodCuttingOptimized(p4, n) << endl;

    return 0;
}