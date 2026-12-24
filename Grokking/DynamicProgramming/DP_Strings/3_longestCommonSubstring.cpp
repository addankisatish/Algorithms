// Recurrence:
// f(i,j) = 1 + f(i-1,j-1) if s1[i-1] == s2[j-1]
// f(i,j) = 0 otherwise (reset, no fallback)
// Base case: f(0,j) = 0, f(i,0) = 0
// Answer: max over all i in [1,n], j in [1,m] of f(i,j)

#include <iostream>
#include <vector>
using namespace std;

// ---------- 1. Recursion ----------
int solveRec(int i, int j, string& s1, string& s2) {
    if (i == 0 || j == 0) return 0;
    if (s1[i - 1] != s2[j - 1]) return 0;      // mismatch -- run resets, no "skip" branch
    return 1 + solveRec(i - 1, j - 1, s1, s2);
}
int lcSubstringRecursive(string s1, string s2) {
    int n = s1.size(), m = s2.size();
    int best = 0;
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            best = max(best, solveRec(i, j, s1, s2));   // answer = max over the whole table
        }
    }
    return best;
}

// ---------- 2. Memoization (top-down) ----------
int solveMemo(int i, int j, string& s1, string& s2, vector<vector<int>>& dp) {
    if (i == 0 || j == 0) return 0;
    if (dp[i][j] != -1) return dp[i][j];
    if (s1[i - 1] != s2[j - 1]) return dp[i][j] = 0;
    return dp[i][j] = 1 + solveMemo(i - 1, j - 1, s1, s2, dp);
}
int lcSubstringMemo(string s1, string s2) {
    int n = s1.size(), m = s2.size();
    vector<vector<int>> dp(n + 1, vector<int>(m + 1, -1));
    int best = 0;
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            best = max(best, solveMemo(i, j, s1, s2, dp));
        }
    }
    return best;
}

// ---------- 3. Tabulation (bottom-up) ----------
int lcSubstringTabulation(string s1, string s2) {
    int n = s1.size(), m = s2.size();
    vector<vector<int>> dp(n + 1, vector<int>(m + 1, 0));
    int best = 0;

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            if (s1[i - 1] == s2[j - 1]) {
                dp[i][j] = 1 + dp[i - 1][j - 1];
                best = max(best, dp[i][j]);
            }
            // else dp[i][j] stays 0 (already initialized) -- run resets
        }
    }
    return best;
}

// ---------- 4. Space-optimized (only need the previous row) ----------
int lcSubstringOptimized(string s1, string s2) {
    int n = s1.size(), m = s2.size();
    vector<int> prev(m + 1, 0);
    int best = 0;

    for (int i = 1; i <= n; i++) {
        vector<int> cur(m + 1, 0);
        for (int j = 1; j <= m; j++) {
            if (s1[i - 1] == s2[j - 1]) {
                cur[j] = 1 + prev[j - 1];
                best = max(best, cur[j]);
            }
        }
        prev = cur;
    }
    return best;
}

string lcSubstrString(const string &s1, const string &s2) {
    int n = s1.size(), m = s2.size();
    vector<vector<int>> dp(n + 1, vector<int>(m + 1, 0));
    int maxLen = 0, endIdx = 0;  // endIdx = end position (exclusive) in s1

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            if (s1[i - 1] == s2[j - 1]) {
                dp[i][j] = 1 + dp[i - 1][j - 1];
                if (dp[i][j] > maxLen) {
                    maxLen = dp[i][j];
                    endIdx = i;
                }
            } else {
                dp[i][j] = 0;
            }
        }
    }

    return s1.substr(endIdx - maxLen, maxLen);
}

int main() {
    string s1 = "abcdxyz", s2 = "xyzabcd";

    cout << "s1 = \"abcdxyz\", s2 = \"xyzabcd\"" << endl;
    cout << "Recursive:        " << lcSubstringRecursive(s1, s2) << endl;
    cout << "Memoization:      " << lcSubstringMemo(s1, s2) << endl;
    cout << "Tabulation:       " << lcSubstringTabulation(s1, s2) << endl;
    cout << "Space-optimized:  " << lcSubstringOptimized(s1, s2) << endl;
    cout << "longest common substring: " << lcSubstrString(s1, s2) << endl;
    return 0;
}