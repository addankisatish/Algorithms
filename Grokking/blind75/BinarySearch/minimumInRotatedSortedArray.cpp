#include <iostream>
#include <vector>
using namespace std;

// Find Minimum in Rotated Sorted Array (LeetCode 153)
// Assumes no duplicate values, and the array was originally sorted ascending
// then rotated at some unknown pivot.
//
// Approach: Binary search comparing nums[mid] to nums[right].
//   - If nums[mid] > nums[right], the minimum must be in the right half
//     (mid is still on the "high" side of the rotation), so left = mid+1.
//   - If nums[mid] <= nums[right], the right half is already sorted
//     relative to mid, so the minimum is at mid or to its left,
//     so right = mid.
// Converges when left == right, pointing at the minimum.


int findMin(vector<int>& nums) {
    int left = 0;
    int right = nums.size()-1;
    while(left < right) {
        int mid = left + (right - left) / 2;
        if(nums[mid] > nums[right]) {
            // minimum should be in the right half
            left = mid + 1;
        } else {
            right = mid;
        }
    }
    return nums[left];
}

int main() {
    vector<int>  nums = {4,5,6,7,0,1,2};
    cout << findMin(nums) << std::endl;
}
