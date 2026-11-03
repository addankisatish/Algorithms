// Recurrence (i = chars consumed from s1, j = chars consumed from s2):

// solve(i, j):
//   if i == 0: return j                       // insert remaining j chars of s2
//   if j == 0: return i                       // delete remaining i chars of s1
//   if s1[i-1] == s2[j-1]: return solve(i-1, j-1)   // free, chars already match
//   else: return 1 + min(
//           solve(i, j-1),     // INSERT s2[j-1]: s2 pointer moves, s1 doesn't
//           solve(i-1, j),     // DELETE s1[i-1]: s1 pointer moves, s2 doesn't
//           solve(i-1, j-1)    // REPLACE s1[i-1]->s2[j-1]: both move
//        )

// dp is sized (n+1) x (m+1) for the same reason as always: 
// the top-level call solve(n, m) can walk down to i==0 or j==0, so both dimensions 
// need indices 0..n / 0..m.

#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
using namespace std;

// ---------- 1. Recursion ----------
int solveRec(int i, int j, string& s1, string& s2) {
    if (i == 0) return j;
    if (j == 0) return i;
    if (s1[i - 1] == s2[j - 1]) {
        return solveRec(i - 1, j - 1, s1, s2);
    }
    int insertOp  = solveRec(i, j - 1, s1, s2);
    int deleteOp  = solveRec(i - 1, j, s1, s2);
    int replaceOp = solveRec(i - 1, j - 1, s1, s2);
    return 1 + min({insertOp, deleteOp, replaceOp});
}
int editDistanceRecursive(string s1, string s2) {
    return solveRec((int)s1.size(), (int)s2.size(), s1, s2);
}

// ---------- 2. Memoization (top-down) ----------
int solveMemo(int i, int j, string& s1, string& s2, vector<vector<int>>& dp) {
    if (i == 0) return j;
    if (j == 0) return i;
    if (dp[i][j] != -1) return dp[i][j];
    if (s1[i - 1] == s2[j - 1]) {
        return dp[i][j] = solveMemo(i - 1, j - 1, s1, s2, dp);
    }
    int insertOp  = solveMemo(i, j - 1, s1, s2, dp);
    int deleteOp  = solveMemo(i - 1, j, s1, s2, dp);
    int replaceOp = solveMemo(i - 1, j - 1, s1, s2, dp);
    return dp[i][j] = 1 + min({insertOp, deleteOp, replaceOp});
}
int editDistanceMemo(string s1, string s2) {
    int n = s1.size(), m = s2.size();
    vector<vector<int>> dp(n + 1, vector<int>(m + 1, -1));
    return solveMemo(n, m, s1, s2, dp);
}

// ---------- 3. Tabulation (bottom-up) ----------
int editDistanceTabulation(string s1, string s2) {
    int n = s1.size(), m = s2.size();
    vector<vector<int>> dp(n + 1, vector<int>(m + 1, 0));

    // base cases: dp[0][j] = j, dp[i][0] = i
    for (int j = 0; j <= m; j++) dp[0][j] = j;
    for (int i = 0; i <= n; i++) dp[i][0] = i;

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            if (s1[i - 1] == s2[j - 1]) {
                dp[i][j] = dp[i - 1][j - 1];
            } else {
                int insertOp  = dp[i][j - 1];
                int deleteOp  = dp[i - 1][j];
                int replaceOp = dp[i - 1][j - 1];
                dp[i][j] = 1 + min({insertOp, deleteOp, replaceOp});
            }
        }
    }
    return dp[n][m];
}

// ---------- 4. Space-optimized (only need the previous row) ----------
int editDistanceOptimized(string s1, string s2) {
    int n = s1.size(), m = s2.size();
    vector<int> prev(m + 1, 0);
    for (int j = 0; j <= m; j++) prev[j] = j;   // dp[0][j] = j

    for (int i = 1; i <= n; i++) {
        vector<int> cur(m + 1, 0);
        cur[0] = i;   // dp[i][0] = i
        for (int j = 1; j <= m; j++) {
            if (s1[i - 1] == s2[j - 1]) {
                cur[j] = prev[j - 1];
            } else {
                int insertOp  = cur[j - 1];
                int deleteOp  = prev[j];
                int replaceOp = prev[j - 1];
                cur[j] = 1 + min({insertOp, deleteOp, replaceOp});
            }
        }
        prev = cur;
    }
    return prev[m];
}

int main() {
    struct TestCase {
        string s1;
        string s2;
        int expected;
    };

    vector<TestCase> tests = {
        {"horse", "ros",     3},  // LeetCode example 1
        {"intention", "execution", 5}, // LeetCode example 2
        {"", "",              0},
        {"", "abc",           3},
        {"abc", "",           3},
        {"abc", "abc",        0},
        {"abc", "abd",        1},  // single replace
        {"kitten", "sitting", 3},  // classic textbook example
        {"a", "b",            1},
        {"same", "same",      0},
    };

    for (auto& t : tests) {
        int r1 = editDistanceRecursive(t.s1, t.s2);
        int r2 = editDistanceMemo(t.s1, t.s2);
        int r3 = editDistanceTabulation(t.s1, t.s2);
        int r4 = editDistanceOptimized(t.s1, t.s2);

        bool allMatch = (r1 == r2 && r2 == r3 && r3 == r4);
        bool pass = allMatch && (r1 == t.expected);

        cout << "s1 = \"" << t.s1 << "\", s2 = \"" << t.s2 << "\""
             << " -> rec=" << r1 << " memo=" << r2 << " tab=" << r3 << " opt=" << r4
             << " (expected " << t.expected << ") "
             << (pass ? "PASS" : "FAIL") << endl;
    }

    return 0;
}