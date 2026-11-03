#include <iostream>
#include <vector>
#include <algorithm>
#include <string>

using namespace std;

vector<vector<int>> threeSum(vector<int>& nums) {
    // Sort the array to enable two-pointer approach and skip duplicates
    sort(nums.begin(), nums.end());
    vector<vector<int>> result;
    int n = nums.size();

    // Iterate through each element as the first element of the triplet
    for (int i = 0; i < n - 2; i++) {
        // Skip duplicate values for the first element
        if (i > 0 && nums[i] == nums[i - 1]) continue;
        // Early termination: if smallest possible sum is positive, no valid triplet
        if (nums[i] > 0) break;
        // Initialize two pointers
        int left = i + 1;
        int right = n - 1;
        // Use two pointers to find pairs that sum to -nums[i]
        while (left < right) {
            int currentSum = nums[i] + nums[left] + nums[right];
            if (currentSum < 0) {
                // Sum too small, move left pointer right to increase sum
                left++;
            } else if (currentSum > 0) {
                // Sum too large, move right pointer left to decrease sum
                right--;
            } else {
                // Found a valid triplet
                result.push_back({nums[i], nums[left], nums[right]});
                // Skip duplicate values for the second element
                while (left < right && nums[left] == nums[left + 1]) left++;
                // Skip duplicate values for the third element
                while (left < right && nums[right] == nums[right - 1]) right--;
                // Move both pointers inward
                left++;
                right--;
            }
        }
    }

    return result;
}

string vectorToString(const vector<int>& v) {
    string s = "[";
    for (int i = 0; i < (int)v.size(); i++) {
        if (i > 0) s += ", ";
        s += to_string(v[i]);
    }
    s += "]";
    return s;
}

string resultToString(const vector<vector<int>>& res) {
    string s = "[";
    for (int i = 0; i < (int)res.size(); i++) {
        if (i > 0) s += ", ";
        s += vectorToString(res[i]);
    }
    s += "]";
    return s;
}

int main() {
    vector<vector<int>> testCases = {
        {-2, 0, 1, 1, 2},
        {1, -1, -1, 0},
        {-4, -2, -1, 0, 1, 2, 3, 4},
        {3, -3, 0, -1, 1, 2, -2},
        {-5, -3, -1, 0, 1, 2, 3, 5},
    };

    for (int idx = 0; idx < (int)testCases.size(); idx++) {
        vector<int> nums = testCases[idx];
        vector<vector<int>> result = threeSum(nums);
        cout << idx + 1 << ".\tInput array: " << vectorToString(testCases[idx]) << endl;
        cout << "\tResult: " << resultToString(result) << endl;
        cout << string(100, '-') << endl;
    }

    return 0;
}