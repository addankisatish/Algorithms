/*********************
 
Problem: Given an integer array nums and a window size k, 
the window slides from left to right one step at a time. Return the maximum of each window.

Idea: Keep a deque of indices whose values are in decreasing order, front to back.

The front is always the index of the current window's maximum.
Before adding i: pop from the back while nums[back] <= nums[i]. Those elements can never be a max again, 
because nums[i] is at least as large and will stay in the window longer.
Expire old elements: if the front index is <= i - k, it has left the window, so pop it from the front.
Record: once i >= k - 1, the window is full, so nums[dq.front()] is the answer for this window.

We store indices, not values, so we can tell when an element has left the window.

*********************/

#include <iostream>
#include <vector>
#include <deque>
using namespace std;

vector<int> maximumInAWindow(vector<int>&nums, int k) {
    int n = nums.size();
    vector<int> result;
    deque<int> dq;

    for(int i = 0; i < k; ++i) {
        // pop all the elements less than current element to maintain monotonic decreasing sequence
        while(!dq.empty() && nums[dq.back()] <= nums[i]) {
            dq.pop_back();
        }
        dq.push_back(i);
    }

    for(int j = k; j < n; ++j) {
        result.push_back(nums[dq.front()]);

        // check if the range is correct .. remove all indices from deque which are not part of this window
        while(!dq.empty() && dq.front() <= j-k) {
            dq.pop_front();
        }

        while(!dq.empty() && nums[dq.back()] <= nums[j]) {
            dq.pop_back();
        }

        dq.push_back(j);
    }
    result.push_back(nums[dq.front()]);

    return result;
}

vector<int> maxSlidingWindowByDeque(vector<int>& nums, int k) {
    int n = nums.size();
    vector<int> result;
    deque<int> dq;                               // indices, values decreasing front to back

    for (int i = 0; i < n; ++i) {
        // 1. remove the front if it left the window
        if (!dq.empty() && dq.front() <= i - k) dq.pop_front();

        // 2. remove smaller-or-equal values from the back
        while (!dq.empty() && nums[dq.back()] <= nums[i]) dq.pop_back();

        // 3. add the new index
        dq.push_back(i);

        // 4. window is full: front holds the max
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
    print(maxSlidingWindowByDeque(t1, 3));       // expected [3, 3, 5, 5, 6, 7]
    print(maximumInAWindow(t1, 3));

    vector<int> t2 = {1};
    print(maxSlidingWindowByDeque(t2, 1));      // expected [1]
    print(maximumInAWindow(t2, 1));

    vector<int> t3 = {9, 8, 7, 6};
    print(maxSlidingWindowByDeque(t3, 2));       // expected [9, 8, 7]
    print(maximumInAWindow(t3, 2));

    vector<int> t4 = {1, 2, 3, 4};
    print(maxSlidingWindowByDeque(t4, 2));       // expected [2, 3, 4]
    print(maximumInAWindow(t4, 2));

    vector<int> t5 = {4, 4, 4, 4};
    print(maxSlidingWindowByDeque(t5, 3));       // expected [4, 4]
    print(maximumInAWindow(t5, 3));

    return 0;
}