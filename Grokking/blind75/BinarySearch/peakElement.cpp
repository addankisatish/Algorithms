// Find Peak Element (a.k.a. "Peak Element" / LeetCode 162)
//
// A peak element is one that is strictly greater than its neighbors.
// nums[-1] and nums[n] are considered to be -infinity (so the first or
// last element can be a peak if it's greater than its single neighbor).
// The array is NOT required to be sorted or unimodal — there can be
// multiple peaks, and you may return the index of ANY one of them.
// (nums[i] != nums[i+1] is guaranteed, so there are no flat plateaus.)
//
// Approach: Binary search.
// At mid, compare nums[mid] to nums[mid+1]:
//   - If nums[mid] < nums[mid+1], the array is "climbing" going right,
//     so a peak must exist somewhere in [mid+1, right]. Move left = mid+1.
//   - Otherwise (nums[mid] > nums[mid+1]), we're on a "downslope" or at
//     a peak already, so a peak must exist in [left, mid]. Move right = mid.
// This works because going in the "uphill" direction always leads to a
// peak (either the array keeps climbing until it hits the boundary,
// which counts as -infinity, or it turns downward, and the turning
// point itself is a peak).
//
// Time Complexity: O(log n)
// Space Complexity: O(1)

#include <iostream>
#include <vector>
using namespace std;

int findPeakElement(const vector<int>& nums) {
    int left = 0, right = (int)nums.size() - 1;

    while (left < right) {
        int mid = left + (right - left) / 2;

        if (nums[mid] < nums[mid + 1]) {
            // climbing uphill -> peak is to the right of mid
            left = mid + 1;
        } else {
            // nums[mid] > nums[mid+1] -> mid could be the peak, or the
            // peak is further left; either way it's in [left, mid]
            right = mid;
        }
    }

    // left == right, pointing at a peak
    return left;
}

int main() {
    struct TestCase {
        vector<int> nums;
        string desc;
    };

    vector<TestCase> tests = {
        {{1, 2, 3, 1}, "single peak in the middle"},
        {{1, 2, 1, 3, 5, 6, 4}, "multiple peaks (2 valid answers: index 1 or 5)"},
        {{1}, "single element"},
        {{1, 2}, "increasing pair -> peak at the end"},
        {{2, 1}, "decreasing pair -> peak at the start"},
        {{5, 4, 3, 2, 1}, "strictly decreasing -> peak at index 0"},
        {{1, 2, 3, 4, 5}, "strictly increasing -> peak at the last index"}
    };

    for (const auto& t : tests) {
        int idx = findPeakElement(t.nums);
        cout << "nums = [";
        for (size_t i = 0; i < t.nums.size(); i++) {
            cout << t.nums[i] << (i + 1 < t.nums.size() ? "," : "");
        }
        cout << "] -> peak index = " << idx
             << " (value = " << t.nums[idx] << ")"
             << "   [" << t.desc << "]" << endl;
    }

    return 0;
}