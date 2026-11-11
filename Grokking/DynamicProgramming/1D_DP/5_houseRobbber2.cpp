// You are given an integer array nums where nums[i] represents the amount of money the ith house has. 
// The houses are arranged in a circle, i.e. the first house and the last house are neighbors.
// You are planning to rob money from the houses, but you cannot rob two adjacent houses because 
// the security system will automatically alert the police if two adjacent houses were both broken into.
// Return the maximum amount of money you can rob without alerting the police.

// The key insight for the circular version (House Robber II): 
// since house 0 and house n-1 are now neighbors too, you can never rob both of them. 
// So the answer is just the max of two linear House Robber problems: 
// one over houses [0, n-2] (excluding the last house), and 
// one over houses [1, n-1] (excluding the first house) — whichever gives more.

#include <iostream>
#include <vector>
using namespace std;

// ---------- 1. Recursion (linear robber over range [start, idx]) ----------
int solveRec(int idx, int start, vector<int>& nums) {
    if (idx == start) return nums[start];
    if (idx < start) return 0;
    int pick    = nums[idx] + solveRec(idx - 2, start, nums);
    int notPick = solveRec(idx - 1, start, nums);
    return max(pick, notPick);
}
int robRangeRec(vector<int>& nums, int start, int end) {
    if (start > end) return 0;
    return solveRec(end, start, nums);
}
int robRecursive(vector<int>& nums) {
    int n = nums.size();
    if (n == 1) return nums[0];
    return max(robRangeRec(nums, 0, n - 2), robRangeRec(nums, 1, n - 1));
}

// ---------- 2. Memoization ----------
int solveMemo(int idx, int start, vector<int>& nums, vector<int>& dp) {
    if (idx == start) return nums[start];
    if (idx < start) return 0;
    if (dp[idx] != -1) return dp[idx];
    int pick    = nums[idx] + solveMemo(idx - 2, start, nums, dp);
    int notPick = solveMemo(idx - 1, start, nums, dp);
    return dp[idx] = max(pick, notPick);
}
int robRangeMemo(vector<int>& nums, int start, int end) {
    if (start > end) return 0;

    vector<int> dp(nums.size(), -1);   // fresh dp vector per range -- can't share across the two calls
    return solveMemo(end, start, nums, dp);
}
int robMemo(vector<int>& nums) {
    int n = nums.size();
    if (n == 1) return nums[0];
    return max(robRangeMemo(nums, 0, n - 2), robRangeMemo(nums, 1, n - 1));
}

// ---------- 3. Tabulation ----------
int robRangeTab(vector<int>& nums, int start, int end) {
    if (start > end) return 0;
    if (start == end) return nums[start];
    int n = end - start + 1;
    vector<int> dp(n, 0);
    dp[0] = nums[start];
    dp[1] = max(nums[start], nums[start + 1]);
    for (int i = 2; i < n; i++) {
        dp[i] = max(nums[start + i] + dp[i - 2], dp[i - 1]);
    }
    return dp[n - 1];
}
int robTabulation(vector<int>& nums) {
    int n = nums.size();
    if (n == 1) return nums[0];
    return max(robRangeTab(nums, 0, n - 2), robRangeTab(nums, 1, n - 1));
}

int main() {
    vector<int> nums = {2, 3, 2};   // circular: houses 0 and 2 ARE neighbors here

    vector<int> n1 = nums, n2 = nums, n3 = nums;

    cout << "houses (circular) = [";
    for (size_t i = 0; i < nums.size(); i++) cout << nums[i] << (i + 1 < nums.size() ? "," : "");
    cout << "]" << endl;

    cout << "Recursive:   " << robRecursive(n1) << endl;
    cout << "Memoization: " << robMemo(n2) << endl;
    cout << "Tabulation:  " << robTabulation(n3) << endl;

    return 0;
}