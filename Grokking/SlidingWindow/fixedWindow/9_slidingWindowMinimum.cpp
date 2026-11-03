#include <iostream>
#include <vector>
#include <deque>
using namespace std;

vector<int> minimumInAWindow(vector<int>& nums, int k) {
    int n = nums.size();
    vector<int> result;
    deque<int> dq;

    for(int i = 0; i < k; ++i) {
        while(!dq.empty() && nums[dq.back()] >= nums[i]) {
            dq.pop_back();
        }
        dq.push_back(i);
    }

    for(int j = k; j < n; ++j) {
        result.push_back(nums[dq.front()]);

        // Remove all the elements that are not part of current window
        while(!dq.empty() && dq.front() <= j - k) {
            dq.pop_front();
        }

        while(!dq.empty() && nums[dq.back()] >= nums[j]) {
            dq.pop_back();
        }

        dq.push_back(j);
    }

    result.push_back(nums[dq.front()]);

    return result;
}

vector<int> minSlidingWindowByDeque(vector<int>& nums, int k) {
    int n = nums.size();
    vector<int> result;
    deque<int> dq;                               // indices, values increasing front to back

    for (int i = 0; i < n; ++i) {
        // 1. expire: remove the front if it left the window
        if (!dq.empty() && dq.front() <= i - k) dq.pop_front();

        // 2. clean the back: remove bigger-or-equal values (flipped from <=)
        while (!dq.empty() && nums[dq.back()] >= nums[i]) dq.pop_back();

        // 3. push the new index
        dq.push_back(i);

        // 4. window is full: front holds the min
        if (i >= k - 1) result.push_back(nums[dq.front()]);
    }
    return result;
}

int main() {
    auto print = [](vector<int> v) {
        cout << "[";
        for (int i = 0; i < (int)v.size(); i++) cout << (i ? ", " : "") << v[i];
        cout << "]\n";
    };

    vector<int> t1 = {1, 3, -1, -3, 5, 3, 6, 7};
    print(minSlidingWindowByDeque(t1, 3));       // expected [-1, -3, -3, -3, 3, 3]
    print(minimumInAWindow(t1, 3));

    vector<int> t2 = {4, 2, 12, 3, 8, 1};
    print(minSlidingWindowByDeque(t2, 3));       // expected [2, 2, 3, 1]
    print(minimumInAWindow(t2, 3));

    vector<int> t3 = {1};
    print(minSlidingWindowByDeque(t3, 1));       // expected [1]
    print(minimumInAWindow(t3, 1));

    vector<int> t4 = {4, 4, 4, 4};
    print(minSlidingWindowByDeque(t4, 3));       // expected [4, 4]
    print(minimumInAWindow(t4, 3));

    return 0;
}