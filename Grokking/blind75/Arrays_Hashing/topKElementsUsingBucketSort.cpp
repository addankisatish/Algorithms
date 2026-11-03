#include <iostream>
#include <vector>
#include <unordered_map>
using namespace std;

class Solution {
public:
    vector<int> topKFrequent(vector<int>& nums, int k) {
        unordered_map<int, int> freq;   // number -> count
        for (int num : nums) {
            freq[num]++;
        }

        int n = nums.size();
        vector<vector<int>> buckets(n + 1);  // buckets[i] = numbers with frequency i

        for (auto& entry : freq) {
            int num = entry.first;
            int count = entry.second;
            buckets[count].push_back(num);
        }

        vector<int> result;
        for (int i = n; i >= 0 && (int)result.size() < k; i--) {
            for (int num : buckets[i]) {
                result.push_back(num);
                if ((int)result.size() == k) break;
            }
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