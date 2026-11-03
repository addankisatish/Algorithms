// Problem: Given an integer array nums and an integer k, 
// pick any k scores so that the difference between the highest and lowest of the chosen scores is as small as possible. 

// Return that minimum difference.

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int minimumDifferenceBySlidingWindow(vector<int> nums, int k) {
    int n = nums.size();
    if (k == 1) return 0;                    // one score: highest == lowest
    sort(nums.begin(), nums.end());

    // 1. Build the first window (indices 0 to k-1)
    int minDiff = nums[k - 1] - nums[0];

    // 2. Slide the window one step at a time
    for (int j = k; j < n; ++j) {
        // window is nums[j-k+1 .. j]: left end is the min, right end is the max
        minDiff = min(minDiff, nums[j] - nums[j - k + 1]);
    }
    return minDiff;
}

int main() {
    cout << minimumDifferenceBySlidingWindow({90}, 1) << "\n";                 // expected 0
    cout << minimumDifferenceBySlidingWindow({9, 4, 1, 7}, 2) << "\n";         // expected 2
    cout << minimumDifferenceBySlidingWindow({87063, 61094, 44530, 21297, 95857, 93551, 9918}, 6) << "\n"; // expected 74560
    cout << minimumDifferenceBySlidingWindow({5, 5, 5, 5}, 3) << "\n";         // expected 0
    return 0;
}