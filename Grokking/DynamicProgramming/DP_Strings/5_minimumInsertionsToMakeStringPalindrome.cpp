// Key insight: the characters already sitting in the Longest Palindromic Subsequence 
// never need an insertion — they already mirror each other.
// Every other character needs a partner inserted somewhere. So:

// minInsertions(s) = n - LPS(s)

// And since LPS(s) = LCS(s, reverse(s)), it's the exact same two-string DP as before — 
// just subtract from n at the end.

// ---------- 1. Recursion ----------
#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

int solveRec(int i, int j, string& s1, string& s2) {
    if (i == 0 || j == 0) return 0;
    if (s1[i - 1] == s2[j - 1]) {
        return 1 + solveRec(i - 1, j - 1, s1, s2);
    }
    return max(solveRec(i - 1, j, s1, s2), solveRec(i, j - 1, s1, s2));
}
int minInsertionsRecursive(string s) {
    string rev = s;
    reverse(rev.begin(), rev.end());
    int n = s.size();
    int lps = solveRec(n, n, s, rev);
    return n - lps;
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
int minInsertionsMemo(string s) {
    string rev = s;
    reverse(rev.begin(), rev.end());
    int n = s.size();
    vector<vector<int>> dp(n + 1, vector<int>(n + 1, -1));
    int lps = solveMemo(n, n, s, rev, dp);
    return n - lps;
}

// ---------- 3. Tabulation (bottom-up) ----------
int minInsertionsTabulation(string s) {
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
    int lps = dp[n][n];
    return n - lps;
}

// ---------- 4. Space-optimized (only need the previous row) ----------
int minInsertionsOptimized(string s) {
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
    int lps = prev[n];
    return n - lps;
}