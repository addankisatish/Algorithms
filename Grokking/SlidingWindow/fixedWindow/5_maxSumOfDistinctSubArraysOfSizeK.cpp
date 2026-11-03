/***************************
You are given an integer array nums and an integer k. 
Find the maximum subarray sum of all the subarrays of nums that meet the following conditions:

The length of the subarray is k, and
All the elements of the subarray are distinct.
Return the maximum subarray sum of all the subarrays that meet the conditions. If no subarray meets the conditions, return 0.

Input: nums = [1,5,4,2,9,9,9], k = 3

Output: 15

Explanation: The subarrays of nums with length 3 are:

[1,5,4] which meets the requirements and has a sum of 10.
[5,4,2] which meets the requirements and has a sum of 11.
[4,2,9] which meets the requirements and has a sum of 15.
[2,9,9] which does not meet the requirements because the element 9 is repeated.
[9,9,9] which does not meet the requirements because the element 9 is repeated.
We return 15 because it is the maximum subarray sum of all the subarrays that meet the conditions

****************************/
#include <iostream>
#include <vector>
#include <unordered_map>
using namespace std;

long long maximumSubarraySum(vector<int>& nums, int k) {
    unordered_map<int, int> freq;
    long long windowSum = 0;
    long long maxSum = 0;

    // Build the first window of size k
    for (int i = 0; i < k; i++) {
        freq[nums[i]]++;
        windowSum += nums[i];
    }
    // Check if the first window has all distinct elements
    if ((int)freq.size() == k) {
        maxSum = windowSum;
    }

    // Slide the window across the rest of the array
    for (int i = k; i < (int)nums.size(); i++) {
        // Add the new element entering the window
        freq[nums[i]]++;
        windowSum += nums[i];

        // Remove the element leaving the window
        int outVal = nums[i - k];
        freq[outVal]--;
        if (freq[outVal] == 0) {
            freq.erase(outVal);
        }
        windowSum -= outVal;

        // Window is valid only when all k elements are distinct
        if ((int)freq.size() == k) {
            maxSum = max(maxSum, windowSum);
        }
    }
    return maxSum;
}