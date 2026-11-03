// Problem

// Given an unsorted array nums, find the length of the longest run of consecutive integers 
// that can be formed from its elements (order in the array doesn't matter — only the values matter). 
// Must run in O(n) time, so sorting (O(n log n)) is not allowed as the primary approach.

// Approach: Hash Set + Smart Starting Points

// Key idea: Put all numbers in a hash set for O(1) lookups. 
// Then, for each number, only start counting a sequence if it's the start of a sequence — 
// i.e., num - 1 is not in the set. This guarantees we never redundantly re-count the same sequence 
// from the middle.

// For each valid starting number, count upward (num+1, num+2, ...) as long as each next number 
// exists in the set, tracking the length.

#include <iostream>
#include <vector>
#include <unordered_set>
using namespace std;

int longestConsecutive(vector<int>& nums) {
    if (nums.empty()) return 0;

    unordered_set<int> numSet(nums.begin(), nums.end());
    int longest = 0;

    for (int num : numSet) {
        // Check if this number is start of a sequence
        if(numSet.find(num-1) == numSet.end()) {
            int length = 1;
            int current = num;
            while(numSet.find(current+1) != numSet.end()) {
                length++;
                current++;
            }
            longest = max(longest, length);
        }
    }
    return longest;
}

int main() {
    vector<int> nums = {100, 4, 200, 1, 3, 2};

    cout << "Longest consecutive sequence length: " << longestConsecutive(nums) << endl;
    // Output: 4  (the sequence is 1, 2, 3, 4)

    return 0;
}