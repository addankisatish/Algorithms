/******************
Problem: Given a binary array nums and an integer k, 
return the length of the longest subarray that contains only 1s after flipping at most k zeros.

Idea: A window can become all 1s if it contains at most k zeros, since you flip each of them. 
So the question becomes: what is the longest window with at most k zeros?

State: zeros, the number of zeros in the window
add: if nums[r] == 0, then zeros++
invalid when: zeros > k
remove: if nums[l] == 0, then zeros--, then l++
update: best = max(best, r - l + 1)

******************/

#include <iostream>
#include <vector>
using namespace std;

int longestOnesBySlidingWindow(vector<int>& nums, int k) {
    int n = nums.size();
    int l = 0, zeros = 0, best = 0;

    for (int r = 0; r < n; ++r) {
        if (nums[r] == 0) zeros++;               // 1. add the right element

        while (zeros > k) {                      // 2. too many zeros: shrink
            if (nums[l] == 0) zeros--;
            l++;
        }

        best = max(best, r - l + 1);             // 3. window is valid, record
    }
    return best;
}

int main() {
    vector<int> t1 = {1,1,1,0,0,0,1,1,1,1,0};
    cout << longestOnesBySlidingWindow(t1, 2) << "\n";   // expected 6

    vector<int> t2 = {0,0,1,1,0,0,1,1,1,0,1,1,0,0,0,1,1,1,1};
    cout << longestOnesBySlidingWindow(t2, 3) << "\n";   // expected 10

    vector<int> t3 = {0,0,0};
    cout << longestOnesBySlidingWindow(t3, 0) << "\n";   // expected 0

    vector<int> t4 = {1,1,1};
    cout << longestOnesBySlidingWindow(t4, 0) << "\n";   // expected 3
    return 0;
}