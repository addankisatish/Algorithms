// Given an integer array nums, return true if you can partition the array into two subsets 
// such that the sum of the elements in both subsets is equal or false otherwise.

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
bool canPartitionRecursive(vector<int>& nums) {
    int totalSum = accumulate(nums.begin(), nums.end(), 0);
    if (totalSum % 2 != 0) return false;
    int target = totalSum / 2;
    int n = nums.size();
    return solveRec(n - 1, target, nums);
}

// ---------- 2. Memoization (top-down) ----------
int solveMemo(int idx, int target, vector<int>& arr, vector<vector<int>>& dp) {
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
bool canPartitionMemo(vector<int>& nums) {
    int totalSum = accumulate(nums.begin(), nums.end(), 0);
    if (totalSum % 2 != 0) return false;
    int target = totalSum / 2;
    int n = nums.size();
    vector<vector<int>> dp(n, vector<int>(target + 1, -1));
    return solveMemo(n - 1, target, nums, dp) == 1;
}

// ---------- 3. Tabulation (bottom-up) ----------
bool canPartitionTabulation(vector<int>& nums) {
    int totalSum = accumulate(nums.begin(), nums.end(), 0);
    if (totalSum % 2 != 0) return false;
    int target = totalSum / 2;
    int n = nums.size();

    vector<vector<bool>> dp(n, vector<bool>(target + 1, false));
    for (int idx = 0; idx < n; idx++) dp[idx][0] = true;
    if (nums[0] <= target) dp[0][nums[0]] = true;

    for (int idx = 1; idx < n; idx++) {
        for (int t = 1; t <= target; t++) {
            bool notTake = dp[idx - 1][t];
            bool take = (nums[idx] <= t) ? dp[idx - 1][t - nums[idx]] : false;
            dp[idx][t] = notTake || take;
        }
    }
    return dp[n - 1][target];
}

// ---------- 4. Space-optimized (only need the previous row) ----------
bool canPartitionOptimized(vector<int>& nums) {
    int totalSum = accumulate(nums.begin(), nums.end(), 0);
    if (totalSum % 2 != 0) return false;
    int target = totalSum / 2;
    int n = nums.size();

    vector<bool> prev(target + 1, false);
    prev[0] = true;
    if (nums[0] <= target) prev[nums[0]] = true;

    for (int idx = 1; idx < n; idx++) {
        vector<bool> cur(target + 1, false);
        cur[0] = true;
        for (int t = 1; t <= target; t++) {
            bool notTake = prev[t];
            bool take = (nums[idx] <= t) ? prev[t - nums[idx]] : false;
            cur[t] = notTake || take;
        }
        prev = cur;
    }
    return prev[target];
}

int main() {
    vector<int> nums = {1, 5, 11, 5};

    auto n1=nums, n2=nums, n3=nums, n4=nums;

    cout << "nums = [1,5,11,5]" << endl;
    cout << "Recursive:        " << boolalpha << canPartitionRecursive(n1) << endl;
    cout << "Memoization:      " << canPartitionMemo(n2) << endl;
    cout << "Tabulation:       " << canPartitionTabulation(n3) << endl;
    cout << "Space-optimized:  " << canPartitionOptimized(n4) << endl;

    return 0;
}