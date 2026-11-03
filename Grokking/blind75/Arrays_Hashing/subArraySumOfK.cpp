#include <iostream>
#include <vector>
#include <unordered_map>
using namespace std;

// Returns number of subarrays whose sum is equal to K.
int subArraySum(vector<int>& nums, int k) {
    int count = 0;
    for(int i = 0; i < nums.size(); ++i) {
        int sum = 0;
        for(int j = i; j < nums.size(); j++) {
            sum +=  nums[j];
            if (sum == k) {
                count++;
            }
        }
    }
    return count;
} 

int subArraySumUsingprefixSum(vector<int>& nums, int k) {
    int count = 0;
    unordered_map<int, int> m; // map of prefix sum, freq
    int len = nums.size();
    vector<int> prefixSum(len);

    // Construct the prefix sum
    prefixSum[0] = nums[0];
    for(int i = 1; i < len; ++i) {
        prefixSum[i] = prefixSum[i-1] + nums[i];
    }

    // loop through the array.
    for(int j = 0; j < len; ++j) {

        if(prefixSum[j] == k) {
            count++;
        }
        int rem = prefixSum[j] - k;
        if(m.find(rem) != m.end()) {
            count += m[rem]; 
        } 

        m[prefixSum[j]]++;
    }
    return count;
}

int main() {
    vector<int> nums = {1, 2, 3};
    cout << subArraySum(nums, 3) << endl;
    cout << subArraySumUsingprefixSum(nums, 3) << endl;
}