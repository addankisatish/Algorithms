#include <iostream>
#include <vector>
#include <string>

using namespace std;

/**
 * Returns the index of any peak element in the vector.
 * A peak is an element strictly greater than its neighbors.
 */
int findPeak(const vector<int>& nums) {
    int l = 0, r = static_cast<int>(nums.size()) - 1;

    // Binary search for a peak
    while (l < r) {
        int mid = (l + r) / 2;

        // If the middle element is less than the next one,
        // we are in an ascending slope → a peak exists on the right side.
        if (nums[mid] < nums[mid + 1]) {
            // Move to the right half (peak is guaranteed there)
            l = mid + 1;
        } else {
            // We are on a descending slope or at a peak.
            // A peak exists on the left side (including mid).
            r = mid;
        }
    }

    // When l == r, this index must be a peak.
    return l;
}

int main() {
    vector<vector<int>> testCases = {
        {1, 2, 3, 1},            // peak at index 2
        {1, 2, 1, 3, 5, 6, 4},   // peak could be 1 or 5
        {10},                    // single element, peak at 0
        {1, 3, 5, 7, 9},         // strictly increasing, peak at last index
        {9, 7, 5, 3, 1}          // strictly decreasing, peak at first index
    };

    for (size_t i = 0; i < testCases.size(); ++i) {
        const auto& nums = testCases[i];
        cout << (i + 1) << ".\tnums = [";
        for (size_t j = 0; j < nums.size(); ++j) {
            cout << nums[j];
            if (j + 1 < nums.size()) cout << ", ";
        }
        cout << "]" << endl;

        int peakIndex = findPeak(nums);
        cout << "\tPeak index = " << peakIndex
             << " with Peak value = " << nums[peakIndex] << endl;
        cout << string(100, '-') << endl;
    }

    return 0;
}
