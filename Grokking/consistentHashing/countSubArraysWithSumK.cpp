#include <iostream>
#include <vector>
#include <unordered_map>
using namespace std;

// 1) Brute force: O(n^2) time, O(1) space. Works with negatives.
int bruteForce(const vector<int>& nums, int k) {
    int n = nums.size(), count = 0;
    for (int i = 0; i < n; i++) {
        long long sum = 0;
        for (int j = i; j < n; j++) {
            sum += nums[j];
            if (sum == k) count++;
        }
    }
    return count;
}

// 2) Sliding window: O(n) time, O(1) space.
//    ONLY valid when all elements are >= 0.
//    Counts subarrays with sum <= k.
int atMost(const vector<int>& nums, int k) {
    if (k < 0) return 0;
    int left = 0, count = 0;
    long long sum = 0;
    for (int right = 0; right < (int)nums.size(); right++) {
        sum += nums[right];
        while (sum > k) sum -= nums[left++];
        count += right - left + 1;   // all subarrays ending at 'right'
    }
    return count;
}

// exactly K = (sum <= K) - (sum <= K-1); this handles zeros correctly
int slidingWindow(const vector<int>& nums, int k) {
    return atMost(nums, k) - atMost(nums, k - 1);
}

// 3) Prefix sum + hash map (from before): O(n), works with negatives.
int prefixMap(const vector<int>& nums, int k) {
    unordered_map<long long, int> freq;
    freq[0] = 1;
    long long sum = 0;
    int count = 0;
    for (int x : nums) {
        sum += x;
        auto it = freq.find(sum - k);
        if (it != freq.end()) count += it->second;
        freq[sum]++;
    }
    return count;
}

int main() {
    int n, k;
    cout << "Enter array size: ";
    cin >> n;

    vector<int> nums(n);
    cout << "Enter " << n << " elements: ";
    bool allNonNegative = true;
    for (int& x : nums) {
        cin >> x;
        if (x < 0) allNonNegative = false;
    }

    cout << "Enter K: ";
    cin >> k;

    cout << "Brute force : " << bruteForce(nums, k) << endl;
    cout << "Prefix map  : " << prefixMap(nums, k) << endl;

    if (allNonNegative)
        cout << "Sliding win : " << slidingWindow(nums, k) << endl;
    else
        cout << "Sliding win : skipped (array has negative numbers)" << endl;

    return 0;
}