// Recurrence — mostly the same as Subset Sum, but summing counts instead of OR-ing booleans:

// f(idx, target) = f(idx-1, target) (skip) + (arr[idx] <= target ? 
// f(idx-1, target - arr[idx]) : 0) (take)

// The gotcha is the base case. With plain existence (Subset Sum), target == 0 is trivially true no 
// matter what — the empty subset always works. But when you're counting, you have to be careful: 
// if arr[0] == 0, there are actually two distinct subsets that sum to 0 at that point — {} (skip the zero) 
// and {arr[0]} (take the zero, which contributes nothing to the sum).
// Treating target==0 as "1 way" unconditionally silently undercounts every time the array contains a zero.

#include <bits/stdc++.h>
using namespace std;

// ---------- 1. Recursion ----------
int solveRec(int idx, int target, vector<int>& arr) {
    if (idx == 0) {
        if (arr[0] == 0) return target == 0 ? 2 : 0;
        return (target == 0) ? 1 : (target == arr[0] ? 1 : 0);
    }
    int notTake = solveRec(idx - 1, target, arr);
    int take = (arr[idx] <= target) ? solveRec(idx - 1, target - arr[idx], arr) : 0;
    return notTake + take;
}
int countSubsetsRecursive(vector<int>& arr, int target) {
    int n = arr.size();
    return solveRec(n - 1, target, arr);
}

// ---------- 2. Memoization (top-down) ----------
int solveMemo(int idx, int target, vector<int>& arr, vector<vector<int>>& dp) {
    if (idx == 0) {
        if (arr[0] == 0) return target == 0 ? 2 : 0;
        return (target == 0) ? 1 : (target == arr[0] ? 1 : 0);
    }
    if (dp[idx][target] != -1) return dp[idx][target];
    int notTake = solveMemo(idx - 1, target, arr, dp);
    int take = (arr[idx] <= target) ? solveMemo(idx - 1, target - arr[idx], arr, dp) : 0;
    return dp[idx][target] = notTake + take;
}
int countSubsetsMemo(vector<int>& arr, int target) {
    int n = arr.size();
    vector<vector<int>> dp(n, vector<int>(target + 1, -1));
    return solveMemo(n - 1, target, arr, dp);
}

// ---------- 3. Tabulation (bottom-up) ----------
int countSubsetsTabulation(vector<int>& arr, int target) {
    int n = arr.size();
    vector<vector<int>> dp(n, vector<int>(target + 1, 0));

    if (arr[0] == 0) {
        dp[0][0] = 2;
    } else {
        dp[0][0] = 1;
        if (arr[0] <= target) dp[0][arr[0]] += 1;
    }

    for (int idx = 1; idx < n; idx++) {
        for (int t = 0; t <= target; t++) {
            int notTake = dp[idx - 1][t];
            int take = (arr[idx] <= t) ? dp[idx - 1][t - arr[idx]] : 0;
            dp[idx][t] = notTake + take;
        }
    }
    return dp[n - 1][target];
}

// ---------- 4. Space-optimized (only need the previous row) ----------
int countSubsetsOptimized(vector<int>& arr, int target) {
    int n = arr.size();
    vector<int> prev(target + 1, 0);

    if (arr[0] == 0) {
        prev[0] = 2;
    } else {
        prev[0] = 1;
        if (arr[0] <= target) prev[arr[0]] += 1;
    }

    for (int idx = 1; idx < n; idx++) {
        vector<int> cur(target + 1, 0);
        for (int t = 0; t <= target; t++) {
            int notTake = prev[t];
            int take = (arr[idx] <= t) ? prev[t - arr[idx]] : 0;
            cur[t] = notTake + take;
        }
        prev = cur;
    }
    return prev[target];
}

int main() {
    vector<int> arr = {1, 2, 3, 3};
    int target = 6;

    auto a1=arr, a2=arr, a3=arr, a4=arr;

    cout << "arr = [1,2,3,3], target = " << target << endl;
    cout << "Recursive:        " << countSubsetsRecursive(a1, target) << endl;
    cout << "Memoization:      " << countSubsetsMemo(a2, target) << endl;
    cout << "Tabulation:       " << countSubsetsTabulation(a3, target) << endl;
    cout << "Space-optimized:  " << countSubsetsOptimized(a4, target) << endl;

    return 0;
}