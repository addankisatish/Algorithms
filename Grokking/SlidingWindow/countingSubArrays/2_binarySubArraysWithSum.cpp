// Problem: Given a binary array nums and an integer goal, 
// return the number of subarrays whose sum is exactly goal.

#include <bits/stdc++.h>
using namespace std;

int atMost(vector<int>& nums, int limit) {
    if (limit < 0) return 0;                     // no subarray has a negative sum
    int n = nums.size();
    int l = 0, sum = 0, count = 0;

    for (int r = 0; r < n; ++r) {
        sum += nums[r];                          // 1. add the right element

        while (sum > limit) {                    // 2. too big: shrink
            sum -= nums[l];
            l++;
        }

        count += r - l + 1;                      // 3. all valid subarrays ending at r
    }
    return count;
}

int numSubarraysWithSumBySlidingWindow(vector<int>& nums, int goal) {
    return atMost(nums, goal) - atMost(nums, goal - 1);
}

int main() {
    vector<int> t1 = {1, 0, 1, 0, 1};
    cout << numSubarraysWithSumBySlidingWindow(t1, 2) << "\n";   // expected 4

    vector<int> t2 = {0, 0, 0, 0, 0};
    cout << numSubarraysWithSumBySlidingWindow(t2, 0) << "\n";   // expected 15

    vector<int> t3 = {1, 1, 1};
    cout << numSubarraysWithSumBySlidingWindow(t3, 5) << "\n";   // expected 0

    vector<int> t4 = {1};
    cout << numSubarraysWithSumBySlidingWindow(t4, 1) << "\n";   // expected 1
    return 0;
}