/************************
 
Problem: Given an array of positive integers nums and an integer k, 
return the number of contiguous subarrays whose product is strictly less than k.

Idea: Expand r and multiply it into the product. 
While the product is >= k, divide out nums[l] and move l. Then r - l + 1 subarrays ending at r are valid.

State: prod
add: prod *= nums[r]
invalid when: prod >= k
remove: prod /= nums[l], then l++
update: count += r - l + 1

Edge case: if k <= 1, no product of positive integers can be below k, so return 0 immediately.
Without this, the shrink loop would push l past r and prod would be divided down to 1 repeatedly, which breaks the logic.

*************************/

#include <bits/stdc++.h>
using namespace std;

int numSubarrayProductLessThanKBySlidingWindow(vector<int>& nums, int k) {
    if (k <= 1) return 0;                        // no positive product can be < 1
    int n = nums.size();
    long long prod = 1;
    int l = 0, count = 0;

    for (int r = 0; r < n; ++r) {
        prod *= nums[r];                         // 1. add the right element

        while (prod >= k) {                      // 2. too large: shrink
            prod /= nums[l];
            l++;
        }

        count += r - l + 1;                      // 3. count valid subarrays ending at r
    }
    return count;
}

int main() {
    vector<int> t1 = {10, 5, 2, 6};
    cout << numSubarrayProductLessThanKBySlidingWindow(t1, 100) << "\n";   // expected 8

    vector<int> t2 = {1, 2, 3};
    cout << numSubarrayProductLessThanKBySlidingWindow(t2, 0) << "\n";     // expected 0

    vector<int> t3 = {1, 1, 1};
    cout << numSubarrayProductLessThanKBySlidingWindow(t3, 2) << "\n";     // expected 6

    vector<int> t4 = {10, 5, 2, 6};
    cout << numSubarrayProductLessThanKBySlidingWindow(t4, 1) << "\n";     // expected 0

    vector<int> t5 = {100};
    cout << numSubarrayProductLessThanKBySlidingWindow(t5, 100) << "\n";   // expected 0
    return 0;
}