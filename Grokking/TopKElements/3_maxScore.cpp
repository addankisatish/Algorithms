// Explore the top K elements pattern by solving a problem where you maximize 
// your score through K operations on an integer array. 

// Learn how to efficiently select elements and update values, using heaps to optimize your approach. 
// This lesson helps you understand the problem constraints and develop a clear solution strategy.

// Statement
// You are given a 0-indexed array of integer nums and an integer k. 
// Your task is to maximize a score through a series of operations. Initially, your score is set to 0.

// In each operation:
// Select an index i (where 0 ≤ i < nums.length).
// Add the value of nums[i] to your score.
// Replace nums[i] with ceil(nums[i] / 3).
// Repeat this process exactly k times and return the highest score you can achieve.

#include <iostream>
#include <vector>
#include <queue>
#include<cmath>
using namespace std;

int maxScore(vector<int> nums, int k) {
    // Create a max-heap using priority queue
    priority_queue<int> maxHeap(nums.begin(), nums.end());

    int score = 0;

    for (int i = 0; i < k; ++i) {
        // Extract the largest element
        int largest = maxHeap.top();
        maxHeap.pop();
        score += largest; // Add the largest element to the score

        // Update the element with (int)ceil(largest / 3.0) and push it back
        int reduced = (int)ceil(largest / 3.0);
        maxHeap.push(reduced);
    }

    return score;
}

int main() {
    vector<pair<vector<int>, int>> testCases = {
        {{12, 18, 24, 6}, 3},
        {{7, 14, 3}, 2},
        {{50, 20, 15, 10, 5}, 4},
        {{8, 16, 5, 12, 3, 7}, 3},
        {{50, 50, 50, 50, 50, 50, 50, 50}, 5},
    };

    for (int i = 0; i < testCases.size(); ++i) {
        const auto& [nums, k] = testCases[i];

        cout << i + 1 << ".\tnums: [";
        for (size_t j = 0; j < nums.size(); ++j) {
            cout << nums[j];
            if (j != nums.size() - 1) cout << ", ";
        }
        cout << "]\n";
        cout << "\tk: " << k << "\n";

        int result = maxScore(nums, k);
        cout << "\n\tMaximum Score: " << result << "\n";
        cout << string(100, '-') << "\n";
    }
    return 0;
}