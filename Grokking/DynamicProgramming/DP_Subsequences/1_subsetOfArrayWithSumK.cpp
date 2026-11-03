#include <bits/stdc++.h>
using namespace std;

// ---------- 1. Recursion ----------
bool solveRec(int idx, int target, vector<int>& arr) {
    if (target == 0) return true;
    if (idx == 0) return arr[0] == target;

    bool notTake = solveRec(idx - 1, target, arr);
    bool take = false;
    if (arr[idx] <= target) {
        take = solveRec(idx - 1, target - arr[idx], arr);
    }
    return notTake || take;
}
bool subsetSumRecursive(vector<int>& arr, int target) {
    int n = arr.size();
    return solveRec(n - 1, target, arr);
}

// ---------- 2. Memoization (top-down) ----------
int solveMemo(int idx, int target, vector<int>& arr, vector<vector<int>>& dp) {
    // dp value: -1 = uncomputed, 0 = false, 1 = true
    if (target == 0) return 1;
    if (idx == 0) return arr[0] == target ? 1 : 0;
    if (dp[idx][target] != -1) return dp[idx][target];

    bool notTake = solveMemo(idx - 1, target, arr, dp);
    bool take = false;
    if (arr[idx] <= target) {
        take = solveMemo(idx - 1, target - arr[idx], arr, dp);
    }
    return dp[idx][target] = (notTake || take) ? 1 : 0;
}
bool subsetSumMemo(vector<int>& arr, int target) {
    int n = arr.size();
    vector<vector<int>> dp(n, vector<int>(target + 1, -1));  // idx: 0..n-1, target: 0..target
    return solveMemo(n - 1, target, arr, dp) == 1;
}

// ---------- 3. Tabulation (bottom-up) ----------
bool subsetSumTabulation(vector<int>& arr, int target) {
    int n = arr.size();
    vector<vector<bool>> dp(n, vector<bool>(target + 1, false));

    for (int idx = 0; idx < n; idx++) dp[idx][0] = true;   // sum 0 always achievable
    if (arr[0] <= target) dp[0][arr[0]] = true;

    for (int idx = 1; idx < n; idx++) {
        for (int t = 1; t <= target; t++) {
            bool notTake = dp[idx - 1][t];
            bool take = (arr[idx] <= t) ? dp[idx - 1][t - arr[idx]] : false;
            dp[idx][t] = notTake || take;
        }
    }
    return dp[n - 1][target];
}

// ---------- 4. Space-optimized (only need the previous row) ----------
bool subsetSumOptimized(vector<int>& arr, int target) {
    int n = arr.size();
    vector<bool> prev(target + 1, false);
    prev[0] = true;
    if (arr[0] <= target) prev[arr[0]] = true;

    for (int idx = 1; idx < n; idx++) {
        vector<bool> cur(target + 1, false);
        cur[0] = true;
        for (int t = 1; t <= target; t++) {
            bool notTake = prev[t];
            bool take = (arr[idx] <= t) ? prev[t - arr[idx]] : false;
            cur[t] = notTake || take;
        }
        prev = cur;
    }
    return prev[target];
}

int main() {
    vector<int> arr = {3, 34, 4, 12, 5, 2};
    int target = 9;

    auto a1=arr, a2=arr, a3=arr, a4=arr;

    cout << "arr = [3,34,4,12,5,2], target = " << target << endl;
    cout << "Recursive:        " << boolalpha << subsetSumRecursive(a1, target) << endl;
    cout << "Memoization:      " << subsetSumMemo(a2, target) << endl;
    cout << "Tabulation:       " << subsetSumTabulation(a3, target) << endl;
    cout << "Space-optimized:  " << subsetSumOptimized(a4, target) << endl;

    return 0;
}