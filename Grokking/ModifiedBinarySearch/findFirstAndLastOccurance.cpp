#include <iostream>
#include <vector>
using namespace std;

// Helper function to find either the first or last occurrence of the target
int findBound(const vector<int>& nums, int target, bool findFirst) {
    int left = 0;
    int right = nums.size() - 1;

    // Binary search to find either the first or last occurrence
    while (left <= right) {
        int mid = left + (right - left) / 2;

        // Found the target
        if (nums[mid] == target) {
            if (findFirst) {
                // Check if this is the first occurrence
                if (mid == left || nums[mid - 1] != target)
                    return mid;
                right = mid - 1;  // Keep searching left side
            } else {
                // Check if this is the last occurrence
                if (mid == right || nums[mid + 1] != target)
                    return mid;
                left = mid + 1;   // Keep searching right side
            }
        }
        // Standard binary search adjustments
        else if (nums[mid] < target)
            left = mid + 1;      // Move toward the right
        else
            right = mid - 1;     // Move toward the left
    }

    // Target not found
    return -1;
}

vector<int> searchRange(vector<int>& nums, int target) {
    // Find first occurrence
    int first = findBound(nums, target, true);
    if (first == -1)
        return {-1, -1};       // Target not present

    // Find last occurrence
    int last = findBound(nums, target, false);
    return {first, last};
}

// Driver code
int main() {
    vector<vector<int>> nums_arr = {
        {5, 7, 7, 8, 8, 10},
        {5, 7, 7, 8, 8, 10},
        {1, 3, 5, 6, 9},
        {2, 2, 2, 3, 4},
        {1, 2, 3, 4, 5, 5, 5}
    };
    
    vector<int> target_arr = {8, 6, 5, 2, 5};

    for (int i = 0; i < nums_arr.size(); ++i) {
        cout << i + 1 << ".\tnums: [";
        for (int j = 0; j < nums_arr[i].size(); ++j) {
            cout << nums_arr[i][j];
            if (j < nums_arr[i].size() - 1) cout << ", ";
        }
        cout << "]\n";
        cout << "\ttarget: " << target_arr[i] << endl << endl;
        vector<int> result = searchRange(nums_arr[i], target_arr[i]);
        cout << "\tFirst and last positions: [" << result[0] << ", " << result[1] << "]\n";
        cout << string(100, '-') << endl;
    }

    return 0;
}