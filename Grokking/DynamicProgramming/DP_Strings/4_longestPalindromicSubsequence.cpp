// The key insight: a subsequence is a palindrome if and only if it reads the same forwards and backwards, 
// which is exactly the definition of a common subsequence between the string and its own reverse. 
// So:

// LPS(s) = LCS(s, reverse(s))

#include <iostream>
#include <vector>
using namespace std;

// ---------- 1. Recursion ----------
int solveRec(int i, int j, string& s1, string& s2) {
    if (i == 0 || j == 0) return 0;
    if (s1[i - 1] == s2[j - 1]) {
        return 1 + solveRec(i - 1, j - 1, s1, s2);
    }
    return max(solveRec(i - 1, j, s1, s2), solveRec(i, j - 1, s1, s2));
}
int lpsRecursive(string s) {
    string rev = s;
    reverse(rev.begin(), rev.end());
    return solveRec(s.size(), rev.size(), s, rev);
}

// ---------- 2. Memoization (top-down) ----------
int solveMemo(int i, int j, string& s1, string& s2, vector<vector<int>>& dp) {
    if (i == 0 || j == 0) return 0;
    if (dp[i][j] != -1) return dp[i][j];
    if (s1[i - 1] == s2[j - 1]) {
        return dp[i][j] = 1 + solveMemo(i - 1, j - 1, s1, s2, dp);
    }
    return dp[i][j] = max(solveMemo(i - 1, j, s1, s2, dp), solveMemo(i, j - 1, s1, s2, dp));
}
int lpsMemo(string s) {
    string rev = s;
    reverse(rev.begin(), rev.end());
    int n = s.size();
    vector<vector<int>> dp(n + 1, vector<int>(n + 1, -1));
    return solveMemo(n, n, s, rev, dp);
}

// ---------- 3. Tabulation (bottom-up) ----------
int lpsTabulation(string s) {
    string rev = s;
    reverse(rev.begin(), rev.end());
    int n = s.size();
    vector<vector<int>> dp(n + 1, vector<int>(n + 1, 0));

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            if (s[i - 1] == rev[j - 1]) {
                dp[i][j] = 1 + dp[i - 1][j - 1];
            } else {
                dp[i][j] = max(dp[i - 1][j], dp[i][j - 1]);
            }
        }
    }
    return dp[n][n];
}

// ---------- 4. Space-optimized (only need the previous row) ----------
int lpsOptimized(string s) {
    string rev = s;
    reverse(rev.begin(), rev.end());
    int n = s.size();
    vector<int> prev(n + 1, 0);

    for (int i = 1; i <= n; i++) {
        vector<int> cur(n + 1, 0);
        for (int j = 1; j <= n; j++) {
            if (s[i - 1] == rev[j - 1]) {
                cur[j] = 1 + prev[j - 1];
            } else {
                cur[j] = max(prev[j], cur[j - 1]);
            }
        }
        prev = cur;
    }
    return prev[n];
}

int main() {
    string s = "bbbab";

    cout << "s = \"bbbab\"" << endl;
    cout << "Recursive:        " << lpsRecursive(s) << endl;
    cout << "Memoization:      " << lpsMemo(s) << endl;
    cout << "Tabulation:       " << lpsTabulation(s) << endl;
    cout << "Space-optimized:  " << lpsOptimized(s) << endl;

    return 0;
}