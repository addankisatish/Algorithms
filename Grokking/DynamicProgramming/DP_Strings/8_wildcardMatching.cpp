// Wildcard Matching (? and *)

// This is a genuinely different shape from Edit Distance, 
// even though both are 2-string DPs: there's no "cost" here, just a yes/no match, 
// and the branching comes entirely from what * is allowed to absorb.

// State: solve(i, j) = does s[0..i) match p[0..j)? 
// (counts, not raw indices — same convention as every 2-string DP so far.)

/********************************
solve(0, 0) = true                              // both empty -> match
solve(i, 0) = false, for i > 0                  // pattern exhausted, string isn't
solve(0, j) = solve(0, j-1) && p[j-1]=='*'      // string exhausted: only OK if
                                                 // remaining pattern is all '*'
solve(i, j), i>0, j>0:
  if p[j-1]=='?' || p[j-1]==s[i-1]:
      solve(i, j) = solve(i-1, j-1)             // consume one char from both
  else if p[j-1]=='*':
      solve(i, j) = solve(i-1, j)               // '*' absorbs s[i-1] (may
                                                 //   absorb more later — j stays)
                  || solve(i, j-1)               // '*' matches empty here,
                                                 //   move past it in pattern
  else:
      solve(i, j) = false                       // literal mismatch
****************************************/

#include <iostream>
#include <string>
#include <vector>
using namespace std;

// ---------- 1. Recursion ----------
bool solveRec(int i, int j, string& s, string& p) {
    if (i == 0 && j == 0) return true;
    if (j == 0) return false;                 // pattern used up, string isn't
    if (i == 0) {
        for(int jj = 1; jj <= j; jj++) {
            if(p[jj-1] != '*') return false;
        }
        return true;
    }
    if (p[j - 1] == '?' || p[j - 1] == s[i - 1]) {
        return solveRec(i - 1, j - 1, s, p);
    } else if (p[j - 1] == '*') {
        return solveRec(i - 1, j, s, p) || solveRec(i, j - 1, s, p);
    } else {
        return false;
    }
}
bool isMatchRecursive(string s, string p) {
    return solveRec((int)s.size(), (int)p.size(), s, p);
}

// ---------- 2. Memoization (top-down) ----------
// dp values: -1 = uncomputed, 0 = false, 1 = true
int solveMemo(int i, int j, string& s, string& p, vector<vector<int>>& dp) {
    if (i == 0 && j == 0) return 1;
    if (j == 0) return 0;
    if (dp[i][j] != -1) return dp[i][j];

    if (i == 0) {
        return dp[i][j] = (solveMemo(0, j - 1, s, p, dp) && p[j - 1] == '*') ? 1 : 0;
    }

    bool result;
    if (p[j - 1] == '?' || p[j - 1] == s[i - 1]) {
        result = solveMemo(i - 1, j - 1, s, p, dp);
    } else if (p[j - 1] == '*') {
        result = solveMemo(i - 1, j, s, p, dp) || solveMemo(i, j - 1, s, p, dp);
    } else {
        result = false;
    }
    return dp[i][j] = result ? 1 : 0;
}
bool isMatchMemo(string s, string p) {
    int n = s.size(), m = p.size();
    vector<vector<int>> dp(n + 1, vector<int>(m + 1, -1));
    return solveMemo(n, m, s, p, dp) == 1;
}

// ---------- 3. Tabulation (bottom-up) ----------
bool isMatchTabulation(string s, string p) {
    int n = s.size(), m = p.size();
    vector<vector<bool>> dp(n + 1, vector<bool>(m + 1, false));

    dp[0][0] = true;
    for (int j = 1; j <= m; j++) {
        dp[0][j] = dp[0][j - 1] && p[j - 1] == '*';
    }
    // dp[i][0] for i > 0 stays false (already initialized)

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            if (p[j - 1] == '?' || p[j - 1] == s[i - 1]) {
                dp[i][j] = dp[i - 1][j - 1];
            } else if (p[j - 1] == '*') {
                dp[i][j] = dp[i - 1][j] || dp[i][j - 1];
            } else {
                dp[i][j] = false;
            }
        }
    }
    return dp[n][m];
}

// ---------- 4. Space-optimized (only need the previous row) ----------
bool isMatchOptimized(string s, string p) {
    int n = s.size(), m = p.size();
    vector<bool> prev(m + 1, false);

    prev[0] = true;   // dp[0][0]
    for (int j = 1; j <= m; j++) {
        prev[j] = prev[j - 1] && p[j - 1] == '*';   // dp[0][j]
    }

    for (int i = 1; i <= n; i++) {
        vector<bool> cur(m + 1, false);
        cur[0] = false;   // dp[i][0], i > 0
        for (int j = 1; j <= m; j++) {
            if (p[j - 1] == '?' || p[j - 1] == s[i - 1]) {
                cur[j] = prev[j - 1];
            } else if (p[j - 1] == '*') {
                cur[j] = prev[j] || cur[j - 1];
            } else {
                cur[j] = false;
            }
        }
        prev = cur;
    }
    return prev[m];
}

int main() {
    struct TestCase {
        string s;
        string p;
        bool expected;
    };

    vector<TestCase> tests = {
        {"aa", "a", false},                       // LeetCode example 1
        {"aa", "*", true},                        // LeetCode example 2
        {"cb", "?a", false},                      // LeetCode example 3
        {"adceb", "*a*b", true},
        {"acdcb", "a*c?b", false},
        {"", "", true},
        {"", "*", true},
        {"", "*a", false},
        {"", "***", true},
        {"abc", "a*c", true},
        {"abc", "*", true},
        {"abc", "?*?", true},
        {"mississippi", "m??*ss*?i*pi", false},   // classic tricky case
        {"aaaaaaaaaaaaab", "a*a*a*a*a*a*a*a*a*a*a*a*a*b", true}, // heavy backtracking
        {"a", "a*", true},
        {"a", "", false},
    };

    for (auto& t : tests) {
        bool r1 = isMatchRecursive(t.s, t.p);
        bool r2 = isMatchMemo(t.s, t.p);
        bool r3 = isMatchTabulation(t.s, t.p);
        bool r4 = isMatchOptimized(t.s, t.p);

        bool allMatch = (r1 == r2 && r2 == r3 && r3 == r4);
        bool pass = allMatch && (r1 == t.expected);

        cout << "s = \"" << t.s << "\", p = \"" << t.p << "\""
             << " -> rec=" << r1 << " memo=" << r2 << " tab=" << r3 << " opt=" << r4
             << " (expected " << t.expected << ") "
             << (pass ? "PASS" : "FAIL") << endl;
    }

    return 0;
}