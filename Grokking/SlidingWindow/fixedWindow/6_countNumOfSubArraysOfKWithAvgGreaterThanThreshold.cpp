/***********************
Number of Sub-arrays of Size K and Average ≥ Threshold

Problem: Given an integer array arr and integers k and threshold, 
return the number of subarrays of length k whose average is greater than or equal to threshold.

Idea: Comparing an average to a threshold is the same as comparing the window sum to k * threshold. 
That avoids division and floating point entirely.

average ≥ threshold ⟺ windowSum ≥ k × threshold
  
**************************/

#include <iostream>
#include <vector>
using namespace std;

int numOfSubarraysBySlidingWindow(vector<int>& arr, int k, int threshold) {
    int n = arr.size();
    if (k > n) return 0;

    long long target = (long long)k * threshold;   // compare sums, not averages
    int count = 0;

    // 1. Build the first window
    long long windowSum = 0;
    for (int i = 0; i < k; ++i) {
        windowSum += arr[i];
    }
    if (windowSum >= target) count++;

    // 2. Slide the window one step at a time
    for (int j = k; j < n; ++j) {
        windowSum += arr[j];                 // add the new right element
        windowSum -= arr[j - k];             // remove the old left element
        if (windowSum >= target) count++;
    }
    return count;
}

int main() {
    vector<int> t1 = {2, 2, 2, 2, 5, 5, 5, 8};
    cout << numOfSubarraysBySlidingWindow(t1, 3, 4) << "\n";   // expected 3

    vector<int> t2 = {11, 13, 17, 23, 29, 31, 7, 5, 2, 3};
    cout << numOfSubarraysBySlidingWindow(t2, 3, 5) << "\n";   // expected 6

    vector<int> t3 = {1, 1, 1};
    cout << numOfSubarraysBySlidingWindow(t3, 3, 2) << "\n";   // expected 0

    vector<int> t4 = {5};
    cout << numOfSubarraysBySlidingWindow(t4, 1, 5) << "\n";   // expected 1 (equal counts)
    return 0;
}