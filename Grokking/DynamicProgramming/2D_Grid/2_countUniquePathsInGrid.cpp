// Given two integers m and n representing the number of rows and columns of a grid, respectively, 
// find the number of distinct paths from the top-left cell (0, 0) to the bottom-right cell (m - 1, n - 1).
// From any cell, you can move only right or down.

#include <iostream>
#include <vector>
using namespace std;

// ---------- 1. Recursion ----------
int solveRec(int i, int j) {
    if (i == 0 || j == 0) return 1;
    return solveRec(i - 1, j) + solveRec(i, j - 1);
}
int uniquePathsRecursive(int m, int n) {
    return solveRec(m - 1, n - 1);
}

// ---------- 2. Memoization (top-down) ----------
int solveMemo(int i, int j, vector<vector<int>>& dp) {
    if (i == 0 || j == 0) return 1;
    if (dp[i][j] != -1) return dp[i][j];
    return dp[i][j] = solveMemo(i - 1, j, dp) + solveMemo(i, j - 1, dp);
}
int uniquePathsMemo(int m, int n) {
    vector<vector<int>> dp(m, vector<int>(n, -1));   // i: 0..m-1, j: 0..n-1
    return solveMemo(m - 1, n - 1, dp);
}

// ---------- 3. Tabulation (bottom-up) ----------
int uniquePathsTabulation(int m, int n) {
    vector<vector<int>> dp(m, vector<int>(n, 1));  // row 0 and column 0 default to 1
    for (int i = 1; i < m; i++) {
        for (int j = 1; j < n; j++) {
            dp[i][j] = dp[i - 1][j] + dp[i][j - 1];
        }
    }
    return dp[m - 1][n - 1];
}

// ---------- 4. Space-optimized (only need the previous row) ----------
int uniquePathsOptimized(int m, int n) {
    vector<int> prev(n, 1);
    for (int i = 1; i < m; i++) {
        vector<int> cur(n, 1);
        for (int j = 1; j < n; j++) {
            cur[j] = prev[j] + cur[j - 1];   // from above (prev) or from the left (cur)
        }
        prev = cur;
    }
    return prev[n - 1];
}

int main() {
    int m = 3, n = 7;

    cout << "m=" << m << ", n=" << n << endl;
    cout << "Recursive:        " << uniquePathsRecursive(m, n) << endl;
    cout << "Memoization:      " << uniquePathsMemo(m, n) << endl;
    cout << "Tabulation:       " << uniquePathsTabulation(m, n) << endl;
    cout << "Space-optimized:  " << uniquePathsOptimized(m, n) << endl;

    return 0;
}