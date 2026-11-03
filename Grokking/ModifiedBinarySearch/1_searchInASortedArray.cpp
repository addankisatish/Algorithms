// The solution uses a modified binary search approach, which searches for a target value 
// in a rotated sorted array. It initializes two pointers, 

// low and high, to represent the current search boundaries. 
// Each iteration calculates the middle index mid and checks if the middle element matches the target. 

// If it does, the index is returned. 
// Otherwise, it checks whether the left half of the current range, from low to mid is sorted. 
// If the left half is sorted and the target lies within this range, the search space is updated to 
// focus on the left half by moving the high pointer to mid-1

// If the target does not lie within the sorted left half, it shifts the low to mid+1 to search 
// the right half. 

// On the other hand, if the right half, from mid to hight is sorted, 
// and the target lies within this sorted section, it updates low to mid+1; otherwise, it moves 
// high to mid-1.  This process continues until the target is found or the search space is fully explored, 
// in which case we return -1

#include <iostream>
#include <vector>

int BinarySearchRotated(std::vector<int>& nums, int target) {
    int low = 0;
    int high = nums.size()-1;
    

    while(low <= high) {
        int mid = low + (high-low)/2;

        if(nums[mid] == target) {
            return mid;
        }

        // check if the left array is sorted.
        if(nums[low] <= nums[mid]) {
            // Check if the target is present in the left half
            if((nums[low] <= target) && (target < nums[mid])) {
                high = mid-1;
            } else {
                low = mid + 1;
            }
        } else {
            // check the target is present in right half
            if((target > nums[mid]) && (target <= nums[high])) {
                low = mid+1;
            } else {
                high = mid -1;
            }
        }
    }
    return -1;
}