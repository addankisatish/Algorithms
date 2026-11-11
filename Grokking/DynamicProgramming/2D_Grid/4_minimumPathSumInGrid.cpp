// Given a m x n grid filled with non-negative numbers, 
// find a path from top left to bottom right, which minimizes the sum of all numbers along its path.

#include <iostream>
#include <vector>
using namespace std;

// ---------- 1. Recursion ----------
int solveRec(int i, int j, vector<vector<int>>& grid) {
    if (i == 0 && j == 0) return grid[0][0];
    if (i == 0) return grid[0][j] + solveRec(0, j - 1, grid);
    if (j == 0) return grid[i][0] + solveRec(i - 1, 0, grid);
    return grid[i][j] + min(solveRec(i - 1, j, grid), solveRec(i, j - 1, grid));
}
int minPathSumRecursive(vector<vector<int>>& grid) {
    int n = grid.size(), m = grid[0].size();
    return solveRec(n - 1, m - 1, grid);
}

// ---------- 2. Memoization (top-down) ----------
int solveMemo(int i, int j, vector<vector<int>>& grid, vector<vector<int>>& dp) {
    if (i == 0 && j == 0) return grid[0][0];
    if (dp[i][j] != -1) return dp[i][j];

    if (i == 0) return dp[i][j] = grid[0][j] + solveMemo(0, j - 1, grid, dp);
    if (j == 0) return dp[i][j] = grid[i][0] + solveMemo(i - 1, 0, grid, dp);
    return dp[i][j] = grid[i][j] + min(solveMemo(i - 1, j, grid, dp), solveMemo(i, j - 1, grid, dp));
}
int minPathSumMemo(vector<vector<int>>& grid) {
    int n = grid.size(), m = grid[0].size();
    vector<vector<int>> dp(n, vector<int>(m, -1));
    return solveMemo(n - 1, m - 1, grid, dp);
}

// ---------- 3. Tabulation (bottom-up) ----------
int minPathSumTabulation(vector<vector<int>>& grid) {
    int n = grid.size(), m = grid[0].size();
    vector<vector<int>> dp(n, vector<int>(m, 0));

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (i == 0 && j == 0) {
                dp[i][j] = grid[0][0];
            } else if (i == 0) {
                dp[i][j] = grid[i][j] + dp[i][j - 1];
            } else if (j == 0) {
                dp[i][j] = grid[i][j] + dp[i - 1][j];
            } else {
                dp[i][j] = grid[i][j] + min(dp[i - 1][j], dp[i][j - 1]);
            }
        }
    }
    return dp[n - 1][m - 1];
}

// ---------- 4. Space-optimized (only need the previous row) ----------
int minPathSumOptimized(vector<vector<int>>& grid) {
    int n = grid.size(), m = grid[0].size();
    vector<int> prev(m, 0);

    for (int i = 0; i < n; i++) {
        vector<int> cur(m, 0);
        for (int j = 0; j < m; j++) {
            if (i == 0 && j == 0) {
                cur[j] = grid[0][0];
            } else if (i == 0) {
                cur[j] = grid[i][j] + cur[j - 1];
            } else if (j == 0) {
                cur[j] = grid[i][j] + prev[j];
            } else {
                cur[j] = grid[i][j] + min(prev[j], cur[j - 1]);
            }
        }
        prev = cur;
    }
    return prev[m - 1];
}

int main() {
    vector<vector<int>> grid = {{1,3,1},{1,5,1},{4,2,1}};

    auto g1=grid, g2=grid, g3=grid, g4=grid;

    cout << "grid = [[1,3,1],[1,5,1],[4,2,1]]" << endl;
    cout << "Recursive:        " << minPathSumRecursive(g1) << endl;
    cout << "Memoization:      " << minPathSumMemo(g2) << endl;
    cout << "Tabulation:       " << minPathSumTabulation(g3) << endl;
    cout << "Space-optimized:  " << minPathSumOptimized(g4) << endl;

    return 0;
}