/**********************

Problem 1: Minimum Size Subarray Sum

Problem: Given an array of positive integers nums and an integer target, 
return the minimal length of a contiguous subarray whose sum is at least target. Return 0 if none exists.

Idea: Expand r, adding to the sum. Once sum >= target, the window is valid.
Shrink from the left as long as it stays valid, recording the length each time.

State: sum
add: sum += nums[r]
valid when: sum >= target
remove: sum -= nums[l], then l++
update (inside loop): best = min(best, r - l + 1)

Why positives matter: removing an element always lowers the sum, and adding always raises it. That monotonic behavior is what makes the shrink logic correct. With negatives, it breaks.
 
***********************/

#include <iostream>
#include <vector>
using namespace std;

int minSubArrayLenBySlidingWindow(int target, vector<int>& nums) {
    int n = nums.size();
    int l = 0;
    long long sum = 0;
    int best = INT_MAX;

    for (int r = 0; r < n; ++r) {
        sum += nums[r];                          // 1. add the right element

        while (sum >= target) {                  // 2. valid: try to shrink
            best = min(best, r - l + 1);         // 3. record inside the loop
            sum -= nums[l];
            l++;
        }
    }
    return best == INT_MAX ? 0 : best;
}

int main() {
    vector<int> t1 = {2, 3, 1, 2, 4, 3};
    cout << minSubArrayLenBySlidingWindow(7, t1) << "\n";    // expected 2 ([4,3])

    vector<int> t2 = {1, 4, 4};
    cout << minSubArrayLenBySlidingWindow(4, t2) << "\n";    // expected 1 ([4])

    vector<int> t3 = {1, 1, 1, 1, 1, 1, 1, 1};
    cout << minSubArrayLenBySlidingWindow(11, t3) << "\n";   // expected 0 (impossible)

    vector<int> t4 = {5};
    cout << minSubArrayLenBySlidingWindow(5, t4) << "\n";    // expected 1
    return 0;
}