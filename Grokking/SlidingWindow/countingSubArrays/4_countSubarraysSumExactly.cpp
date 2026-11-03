#include <bits/stdc++.h>
using namespace std;

long long countSubarraysSumAtMost(vector<int>& nums, int target) {
    if (target < 0) return 0;                    // a sum can't be negative
    int n = nums.size();
    long long sum = 0, count = 0;
    int l = 0;

    for (int r = 0; r < n; ++r) {
        sum += nums[r];                          // 1. add the right element

        while (sum > target) {                   // 2. too big: shrink
            sum -= nums[l];
            l++;
        }

        count += r - l + 1;                      // 3. count valid subarrays ending at r
    }
    return count;
}

long long countSubarraysSumExactly(vector<int>& nums, int target) {
    return countSubarraysSumAtMost(nums, target) - countSubarraysSumAtMost(nums, target - 1);
}

int main() {
    vector<int> t1 = {1, 0, 1, 0, 1};
    cout << countSubarraysSumExactly(t1, 2) << "\n";   // expected 4

    vector<int> t2 = {0, 0, 0};
    cout << countSubarraysSumExactly(t2, 0) << "\n";   // expected 6

    vector<int> t3 = {2, 1, 3};
    cout << countSubarraysSumExactly(t3, 4) << "\n";   // expected 1 ([1,3])

    vector<int> t4 = {5, 6};
    cout << countSubarraysSumExactly(t4, 3) << "\n";   // expected 0
    return 0;
}