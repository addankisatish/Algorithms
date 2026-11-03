#include <iostream>
#include <vector>
#include <cmath>    // for abs
using namespace std;

// Function to return sorted squares of a sorted array
vector<int> sortedSquares(vector<int>& nums) {
    int n = nums.size();
    
    // Create a result array of the same size initialized with zeros
    vector<int> res(n, 0);
    
    // Two pointers: one starting from the left, one from the right
    int left = 0, right = n - 1;
    
    // Position to fill in the result array, starting from the last index
    int pos = n - 1;
    
    // Process until the two pointers cross
    while (left <= right) {
        // Compare absolute values at both ends
        if (abs(nums[left]) > abs(nums[right])) {
            // If left value is larger, square it and place it at 'pos'
            res[pos] = nums[left] * nums[left];
            left++;  // Move left pointer inward
        } else {
            // Otherwise, square the right value and place it at 'pos'
            res[pos] = nums[right] * nums[right];
            right--;  // Move right pointer inward
        }
        
        // Move the position marker leftward in the result array
        pos--;
    }
    
    // Return the sorted squares array
    return res;
}

// Main function with test cases
int main() {
    vector<vector<int>> testCases = {
        {-4, -1, 0, 3, 10},    // mix of negatives and positives
        {-7, -3, 2, 3, 11},    // another mix
        {0, 1, 2, 3, 4},       // all non-negative
        {-5, -4, -3, -2, -1},  // all negative
        {1}                    // single element
    };
    
    for (int i = 0; i < testCases.size(); i++) {
        cout << i + 1 << ".\tnums = [";
        for (int j = 0; j < testCases[i].size(); j++) {
            cout << testCases[i][j];
            if (j != testCases[i].size() - 1) cout << ", ";
        }
        cout << "]" << endl;
        
        vector<int> output = sortedSquares(testCases[i]);
        cout << "\tOutput = [";
        for (int j = 0; j < output.size(); j++) {
            cout << output[j];
            if (j != output.size() - 1) cout << ", ";
        }
        cout << "]" << endl;
        
        cout << "----------------------------------------------------------------------------------------------------" << endl;
    }
    
    return 0;
}