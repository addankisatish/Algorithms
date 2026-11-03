#include <iostream>
#include <vector>
using namespace std;
 
int findPeakElement(const vector<int>& nums) {
    if(nums.size() == 1) {
        return 0;
    }
    if(nums.size() == 2) {
        if(nums[0] < nums[1]) return 0;
        else return 1;
    }
    
    int left = 1, right = (int)nums.size() - 2;
    while(left <= right) {
        int mid = left + (right - left)/2;

        // Check if the mid is the peak element
        if((nums[mid-1] < nums[mid]) && (nums[mid] > nums[mid+1])) {
            return mid;
        }
        if(nums[mid-1] < nums[mid]) {
            left = mid + 1;
        }
        else {
            right - mid - 1;
        }
    }
    return -1;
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