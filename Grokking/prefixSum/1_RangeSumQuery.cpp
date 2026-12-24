// Given an integer array nums, handle multiple queries of the following type:
// Calculate the sum of the elements of nums between indices left and right inclusive where left <= right.

#include <iostream>
#include <vector>
using namespace std;

// We size the array at n + 1 and set prefix[0] = 0 so the formula stays uniform when left = 0. 
// With this layout, prefix[left] for left = 0 is the padding zero, so prefix[right + 1] - prefix[0] 
// correctly returns the sum from index 0.

// Without the padding, the query would need a branch: return prefix[right] when left is 0, 
// and prefix[right] - prefix[left - 1] otherwise. The leading zero removes that special case.

class NumArray {
    vector<long long> prefix;   // prefix[i] = sum of nums[0..i-1]
public:
    NumArray(vector<int>& nums) {
        prefix.assign(nums.size() + 1, 0);
        for (int i = 0; i < (int)nums.size(); i++)
            prefix[i + 1] = prefix[i] + nums[i];
    }

    int sumRange(int left, int right) {
        return (int)(prefix[right + 1] - prefix[left]);
    }
};

int main() {
    vector<int> nums = {-2, 0, 3, -5, 2, -1};
    NumArray obj(nums);

    cout << obj.sumRange(0, 2) << "\n";   // -2 + 0 + 3            = 1
    cout << obj.sumRange(2, 5) << "\n";   // 3 - 5 + 2 - 1         = -1
    cout << obj.sumRange(0, 5) << "\n";   // whole array           = -3
    cout << obj.sumRange(3, 3) << "\n";   // single element        = -5
    return 0;
}