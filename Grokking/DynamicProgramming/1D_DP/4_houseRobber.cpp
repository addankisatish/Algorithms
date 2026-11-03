// You are given an integer array nums where nums[i] represents 
// the amount of money the ith house has. 
// The houses are arranged in a straight line, i.e. the ith house is the neighbor of the 
// (i-1)th and (i+1)th house.

// You are planning to rob money from the houses, but you cannot rob two adjacent houses 
// because the security system will automatically alert the police 
// if two adjacent houses were both broken into.

// Return the maximum amount of money you can rob without alerting the police.
#include <iostream>
#include <vector>
using namespace std;

int solveRec(int idx, vector<int>& nums) {
    if(idx == 0) {
        return nums[0];
    }
    if(idx < 0) {
        return 0;
    }

    int pick = nums[idx] + solveRec(idx-2, nums);
    int notPick = solveRec(idx-1, nums);

    return max(pick, notPick);
}

int robRecursive(vector<int>& nums) {
    int n = nums.size();
    return solveRec(n - 1, nums);
}

int solveMemo(int idx, vector<int>& nums, vector<int>& dp) {
    if(idx == 0) {
        return nums[0];
    }
    if(idx < 0) {
        return 0;
    }

    if(dp[idx] !=  -1) {
        return dp[idx];
    }

    int pick = nums[idx] + solveMemo(idx-2, nums, dp);
    int notPick = solveMemo(idx-1, nums, dp);

    return dp[idx] = max(pick, notPick);
}

int robMemo(vector<int>& nums) {
    int n = nums.size();
    vector<int> dp(n, -1);
    return solveMemo(n - 1, nums, dp);
}

int robTabulation(vector<int>& nums) {
    int n = nums.size();
    vector<int> dp(n, 0);
    dp[0] = nums[0];

    for (int idx = 1; idx < n; idx++) {
        int pick    = nums[idx] + (idx - 2 >= 0 ? dp[idx - 2] : 0);
        int notPick = dp[idx - 1];
        dp[idx] = max(pick, notPick);
    }

    return dp[n - 1];
}

int robOptimized(vector<int>& nums) {
    int n = nums.size();
    int prev2 = 0, prev1 = nums[0];

    for (int idx = 1; idx < n; idx++) {
        int cur = max(nums[idx] + prev2, prev1);
        prev2 = prev1;
        prev1 = cur;
    }

    return prev1;
}

int main() {
    vector<int> nums = {2, 7, 9, 3, 1};

    // Note: recursive/memo versions consume their own dp vector,
    // so pass fresh copies if calling more than one on the same input.
    vector<int> n1 = nums, n2 = nums, n3 = nums, n4 = nums;

    cout << "houses = [";
    for (size_t i = 0; i < nums.size(); i++) {
        cout << nums[i] << (i + 1 < nums.size() ? "," : "");
    }
    cout << "]" << endl;

    cout << "Recursive:        " << robRecursive(n1) << endl;
    cout << "Memoization:      " << robMemo(n2) << endl;
    cout << "Tabulation:       " << robTabulation(n3) << endl;
    cout << "Space-optimized:  " << robOptimized(n4) << endl;

    return 0;
}