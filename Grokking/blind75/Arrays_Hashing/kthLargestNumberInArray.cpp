// Simple approach - using sorting
#include <iostream>
#include <algorithm>
#include <vector>
#include <queue>
#include <cstdlib>
#include <ctime>
using namespace std;

class Solution1 {
public:
    int findKthLargest(vector<int>& nums, int k) {
        sort(nums.begin(), nums.end());  // sort descending
        return nums[nums.size() - k];
    }
};

// Using min-Heap
class Solution2 {
public:
    int findKthLargest(vector<int>& nums, int k) {
        priority_queue<int, vector<int>, greater<int>> minHeap;  // min-heap

        for (int num : nums) {
            minHeap.push(num);
            if ((int)minHeap.size() > k) {
                minHeap.pop();  // remove smallest, keep only the k largest seen so far
            }
        }

        return minHeap.top();  // smallest of the k largest = the kth largest overall
    }
};

class Solution3 {
public:
    int findKthLargest(vector<int>& nums, int k) {
        int targetIndex = nums.size() - k;  // index of kth largest in sorted ascending array
        return quickSelect(nums, 0, nums.size() - 1, targetIndex);
    }

private:
    int quickSelect(vector<int>& nums, int left, int right, int targetIndex) {
        if (left == right) return nums[left];

        int pivotIndex = partition(nums, left, right);

        if (pivotIndex == targetIndex) {
            return nums[pivotIndex];
        } else if (pivotIndex < targetIndex) {
            return quickSelect(nums, pivotIndex + 1, right, targetIndex);
        } else {
            return quickSelect(nums, left, pivotIndex - 1, targetIndex);
        }
    }

    int partition(vector<int>& nums, int left, int right) {
        int pivotValue = nums[right];  // pivot is always the last element in the range
        int storeIndex = left;

        for (int i = left; i < right; i++) {
            if (nums[i] < pivotValue) {
                swap(nums[i], nums[storeIndex]);
                storeIndex++;
            }
        }

        swap(nums[storeIndex], nums[right]);  // move pivot to its final sorted position
        return storeIndex;
    }
};

int main() {
    vector<int> nums = {3,2,3,1,2,4,5,5,6};
    Solution1 sol1;
    cout << sol1.findKthLargest(nums, 4) << endl;

    Solution2 sol2;
    cout << sol2.findKthLargest(nums, 4) << endl;

    Solution3 sol3;
    cout << sol3.findKthLargest(nums, 4) << endl;
}