#include <iostream>
#include <vector>
using namespace std;

int minSubArrayStartBySlidingWindow(int target, vector<int>& nums) {
    int n = nums.size();
    int l = 0;
    long long sum = 0;
    int best = INT_MAX;
    int bestStart = -1;

    for (int r = 0; r < n; ++r) {
        sum += nums[r];                          // 1. add the right element

        while (sum >= target) {                  // 2. valid: try to shrink
            if (r - l + 1 < best) {              // 3. strictly shorter: record length and start
                best = r - l + 1;
                bestStart = l;
            }
            sum -= nums[l];
            l++;
        }
    }
    return bestStart;
}

int main() {
    vector<int> t1 = {2, 3, 1, 2, 4, 3};
    cout << minSubArrayStartBySlidingWindow(7, t1) << "\n";    // expected 4 ([4,3] starts at index 4)

    vector<int> t2 = {1, 4, 4};
    cout << minSubArrayStartBySlidingWindow(4, t2) << "\n";    // expected 1 (first [4], not index 2)

    vector<int> t3 = {1, 1, 1, 1, 1, 1, 1, 1};
    cout << minSubArrayStartBySlidingWindow(11, t3) << "\n";   // expected -1 (impossible)

    vector<int> t4 = {5};
    cout << minSubArrayStartBySlidingWindow(5, t4) << "\n";    // expected 0
    return 0;
}