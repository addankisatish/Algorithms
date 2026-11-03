// Key insight: whatever characters s1 and s2 share in order — their Longest Common Subsequence — 
// should stay untouched. Everything else in s1 gets deleted; everything else in s2 gets inserted.

// LCS = LongestCommonSubsequence(s1, s2)
// deletions  = len(s1) - LCS   (chars in s1 not part of the LCS)
// insertions = len(s2) - LCS   (chars in s2 not part of the LCS)
// totalOps   = deletions + insertions = len(s1) + len(s2) - 2*LCS

#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
using namespace std;

struct Result {
    int lcs;
    int deletions;
    int insertions;
    int totalOps;
};

Result buildResult(int lcs, int n, int m) {
    Result r;
    r.lcs = lcs;
    r.deletions = n - lcs;
    r.insertions = m - lcs;
    r.totalOps = r.deletions + r.insertions;
    return r;
}

// ---------- 1. Recursion ----------
int solveRec(int i, int j, string& s1, string& s2) {
    if (i == 0 || j == 0) return 0;
    if (s1[i - 1] == s2[j - 1]) {
        return 1 + solveRec(i - 1, j - 1, s1, s2);
    }
    return max(solveRec(i - 1, j, s1, s2), solveRec(i, j - 1, s1, s2));
}
Result minInsDelRecursive(string s1, string s2) {
    int n = s1.size(), m = s2.size();
    int lcs = solveRec(n, m, s1, s2);
    return buildResult(lcs, n, m);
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
Result minInsDelMemo(string s1, string s2) {
    int n = s1.size(), m = s2.size();
    vector<vector<int>> dp(n + 1, vector<int>(m + 1, -1));
    int lcs = solveMemo(n, m, s1, s2, dp);
    return buildResult(lcs, n, m);
}

// ---------- 3. Tabulation (bottom-up) ----------
Result minInsDelTabulation(string s1, string s2) {
    int n = s1.size(), m = s2.size();
    vector<vector<int>> dp(n + 1, vector<int>(m + 1, 0));
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            if (s1[i - 1] == s2[j - 1]) {
                dp[i][j] = 1 + dp[i - 1][j - 1];
            } else {
                dp[i][j] = max(dp[i - 1][j], dp[i][j - 1]);
            }
        }
    }
    int lcs = dp[n][m];
    return buildResult(lcs, n, m);
}

// ---------- 4. Space-optimized (only need the previous row) ----------
Result minInsDelOptimized(string s1, string s2) {
    int n = s1.size(), m = s2.size();
    vector<int> prev(m + 1, 0);
    for (int i = 1; i <= n; i++) {
        vector<int> cur(m + 1, 0);
        for (int j = 1; j <= m; j++) {
            if (s1[i - 1] == s2[j - 1]) {
                cur[j] = 1 + prev[j - 1];
            } else {
                cur[j] = max(prev[j], cur[j - 1]);
            }
        }
        prev = cur;
    }
    int lcs = prev[m];
    return buildResult(lcs, n, m);
}

int main() {
    struct TestCase {
        string s1;
        string s2;
        int expectedLcs;
        int expectedDel;
        int expectedIns;
        int expectedTotal;
    };

    vector<TestCase> tests = {
        {"heap", "pea",     2, 2, 1, 3},   // classic example
        {"abc", "abc",      3, 0, 0, 0},   // identical -> no ops
        {"abc", "xyz",      0, 3, 3, 6},   // disjoint -> delete all, insert all
        {"", "abc",         0, 0, 3, 3},   // s1 empty
        {"abc", "",         0, 3, 0, 3},   // s2 empty
        {"sea", "eat",      2, 1, 1, 2},   // LeetCode 583 example
        {"abcde", "ace",    3, 2, 0, 2},   // s2 is a subsequence of s1 -> only deletions
        {"ace", "abcde",    3, 0, 2, 2},   // s1 is a subsequence of s2 -> only insertions
    };

    for (auto& t : tests) {
        Result r1 = minInsDelRecursive(t.s1, t.s2);
        Result r2 = minInsDelMemo(t.s1, t.s2);
        Result r3 = minInsDelTabulation(t.s1, t.s2);
        Result r4 = minInsDelOptimized(t.s1, t.s2);

        bool allMatch =
            r1.lcs == r2.lcs && r2.lcs == r3.lcs && r3.lcs == r4.lcs &&
            r1.deletions == r2.deletions && r2.deletions == r3.deletions && r3.deletions == r4.deletions &&
            r1.insertions == r2.insertions && r2.insertions == r3.insertions && r3.insertions == r4.insertions &&
            r1.totalOps == r2.totalOps && r2.totalOps == r3.totalOps && r3.totalOps == r4.totalOps;

        bool pass = allMatch &&
            r1.lcs == t.expectedLcs &&
            r1.deletions == t.expectedDel &&
            r1.insertions == t.expectedIns &&
            r1.totalOps == t.expectedTotal;

        cout << "s1 = \"" << t.s1 << "\", s2 = \"" << t.s2 << "\" -> "
             << "lcs=" << r1.lcs
             << " del=" << r1.deletions
             << " ins=" << r1.insertions
             << " total=" << r1.totalOps
             << "  (expected lcs=" << t.expectedLcs
             << " del=" << t.expectedDel
             << " ins=" << t.expectedIns
             << " total=" << t.expectedTotal << ") "
             << (pass ? "PASS" : "FAIL") << endl;
    }

    return 0;
}