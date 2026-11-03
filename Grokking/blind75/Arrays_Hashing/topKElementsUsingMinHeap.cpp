// Given an integer array nums and an integer k, return the k most frequent elements within the array.

// Min-Heap Approach (O(n log k))

#include <iostream>
#include <queue>
#include <unordered_map>
using namespace std;

class Solution {
public:
    vector<int> topKFrequent(vector<int>& nums, int k) {
        unordered_map<int, int> freq;
        for (int num : nums) freq[num]++;

        // min-heap of {frequency, number}, keeps k largest frequencies
        priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> minHeap;

        for (auto& entry : freq) {
            minHeap.push({entry.second, entry.first});
            if ((int)minHeap.size() > k) {
                minHeap.pop();  // remove smallest frequency, keep heap size == k
            }
        }

        vector<int> result;
        while (!minHeap.empty()) {
            result.push_back(minHeap.top().second);
            minHeap.pop();
        }

        return result;
    }
};

int main() {
    vector<int> nums = {1, 1, 1, 2, 2, 3};
    int k = 2;

    Solution sol;
    vector<int> result = sol.topKFrequent(nums, k);

    cout << "Top " << k << " frequent elements: ";
    for (int x : result) cout << x << " ";
    cout << endl;

    return 0;
}