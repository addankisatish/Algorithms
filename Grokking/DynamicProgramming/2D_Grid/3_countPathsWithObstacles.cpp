#include <iostream>
#include <vector>
using namespace std;

// ---------- 1. Recursion ----------
int solveRec(int i, int j, vector<vector<int>>& grid) {
    if (grid[i][j] == 1) return 0;
    if (i == 0 && j == 0) return 1;

    int up   = (i > 0) ? solveRec(i - 1, j, grid) : 0;
    int left = (j > 0) ? solveRec(i, j - 1, grid) : 0;
    return up + left;
}
int uniquePathsWithObstaclesRec(vector<vector<int>>& grid) {
    int n = grid.size(), m = grid[0].size();
    return solveRec(n - 1, m - 1, grid);
}

// ---------- 2. Memoization (top-down) ----------
int solveMemo(int i, int j, vector<vector<int>>& grid, vector<vector<int>>& dp) {
    if (grid[i][j] == 1) return 0;
    if (i == 0 && j == 0) return 1;
    if (dp[i][j] != -1) return dp[i][j];

    int up   = (i > 0) ? solveMemo(i - 1, j, grid, dp) : 0;
    int left = (j > 0) ? solveMemo(i, j - 1, grid, dp) : 0;
    return dp[i][j] = up + left;
}
int uniquePathsWithObstaclesMemo(vector<vector<int>>& grid) {
    int n = grid.size(), m = grid[0].size();
    vector<vector<int>> dp(n, vector<int>(m, -1));
    return solveMemo(n - 1, m - 1, grid, dp);
}

// ---------- 3. Tabulation (bottom-up) ----------
int uniquePathsWithObstaclesTab(vector<vector<int>>& grid) {
    int n = grid.size(), m = grid[0].size();
    vector<vector<int>> dp(n, vector<int>(m, 0));

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (grid[i][j] == 1) {
                dp[i][j] = 0;
            } else if (i == 0 && j == 0) {
                dp[i][j] = 1;
            } else {
                int up   = (i > 0) ? dp[i - 1][j] : 0;
                int left = (j > 0) ? dp[i][j - 1] : 0;
                dp[i][j] = up + left;
            }
        }
    }
    return dp[n - 1][m - 1];
}

// ---------- 4. Space-optimized (only need the previous row) ----------
int uniquePathsWithObstaclesOpt(vector<vector<int>>& grid) {
    int n = grid.size(), m = grid[0].size();
    vector<int> prev(m, 0);

    for (int i = 0; i < n; i++) {
        vector<int> cur(m, 0);
        for (int j = 0; j < m; j++) {
            if (grid[i][j] == 1) {
                cur[j] = 0;
            } else if (i == 0 && j == 0) {
                cur[j] = 1;
            } else {
                int up   = (i > 0) ? prev[j] : 0;
                int left = (j > 0) ? cur[j - 1] : 0;
                cur[j] = up + left;
            }
        }
        prev = cur;
    }
    return prev[m - 1];
}

int main() {
    vector<vector<int>> grid = {{0,0,0},{0,1,0},{0,0,0}};

    auto g1=grid, g2=grid, g3=grid, g4=grid;

    cout << "grid = [[0,0,0],[0,1,0],[0,0,0]]" << endl;
    cout << "Recursive:        " << uniquePathsWithObstaclesRec(g1) << endl;
    cout << "Memoization:      " << uniquePathsWithObstaclesMemo(g2) << endl;
    cout << "Tabulation:       " << uniquePathsWithObstaclesTab(g3) << endl;
    cout << "Space-optimized:  " << uniquePathsWithObstaclesOpt(g4) << endl;

    return 0;
}