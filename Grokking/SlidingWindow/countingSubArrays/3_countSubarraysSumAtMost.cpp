#include <bits/stdc++.h>
using namespace std;

long long countSubarraysSumAtMost(vector<int>& nums, int target) {
    if (target < 0) return 0;                    // positive/non-negative sums can't be negative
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

int main() {
    vector<int> t1 = {1, 2, 3};
    cout << countSubarraysSumAtMost(t1, 3) << "\n";    // expected 4: [1],[2],[3],[1,2]

    vector<int> t2 = {2, 1, 3};
    cout << countSubarraysSumAtMost(t2, 4) << "\n";    // expected 5: [2],[1],[3],[2,1],[1,3]

    vector<int> t3 = {5, 6};
    cout << countSubarraysSumAtMost(t3, 4) << "\n";    // expected 0

    vector<int> t4 = {1, 1, 1};
    cout << countSubarraysSumAtMost(t4, 10) << "\n";   // expected 6 (all subarrays)
    return 0;
}