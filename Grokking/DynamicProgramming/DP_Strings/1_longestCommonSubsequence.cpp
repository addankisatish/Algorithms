#include <iostream>
#include <string>
#include <vector>
using namespace std;

// Using simple recursion
int solve(int i, int j, string& text1, string& text2) {
    if (i == 0 || j == 0) return 0;   // empty prefix

    if (text1[i-1] == text2[j-1]) {
        return 1 + solve(i - 1, j - 1, text1, text2);
    } else {
        return max(solve(i - 1, j, text1, text2),
                    solve(i, j - 1, text1, text2));
    }
}

int longestCommonSubsequence(string text1, string text2) {
    int n = text1.size(), m = text2.size();
    return solve(n, m, text1, text2);   // whole strings → call with full lengths
}

// =================================

class Solution {
    vector<vector<int>> memo;

    int solve(int i, int j, string& text1, string& text2) {
        if (i == 0 || j == 0) return 0;
        if (memo[i][j] != -1) return memo[i][j];

        if (text1[i-1] == text2[j-1]) {
            memo[i][j] = 1 + solve(i - 1, j - 1, text1, text2);
        } else {
            memo[i][j] = max(solve(i - 1, j, text1, text2),
                              solve(i, j - 1, text1, text2));
        }
        return memo[i][j];
    }

public:
    int longestCommonSubsequence(string text1, string text2) {
        int n = text1.size(), m = text2.size();
        memo.assign(n + 1, vector<int>(m + 1, -1));
        return solve(n, m, text1, text2);
    }
};

// Tabulation
int longestCommonSubsequence(string text1, string text2) {
    int n = text1.size(), m = text2.size();
    vector<vector<int>> dp(n + 1, vector<int>(m + 1, 0));

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            if (text1[i-1] == text2[j-1])
                dp[i][j] = dp[i-1][j-1] + 1;
            else
                dp[i][j] = max(dp[i-1][j], dp[i][j-1]);
        }
    }
    return dp[n][m];
}

// ---------- 1. Length only (space-optimized, O(M) space) ----------
int lcsLength(const string &s1, const string &s2) {
    int n = s1.size(), m = s2.size();
    vector<int> prev(m + 1, 0), curr(m + 1, 0);

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            if (s1[i - 1] == s2[j - 1])
                curr[j] = 1 + prev[j - 1];
            else
                curr[j] = max(prev[j], curr[j - 1]);
        }
        prev = curr;
    }
    return prev[m];
}