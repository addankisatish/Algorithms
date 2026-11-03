#include <iostream>
#include <vector>
using namespace std;

double findMaxAverage(vector<int>& nums, int k) {
    int n = nums.size();
    int maxSum = INT_MIN;

    for(int i = 0; i <= n-k; ++i) {
        int sum = 0;
        for(int j = i; j < i + k; ++j) {
            sum += nums[j];
        }
        maxSum = max(sum, maxSum);
    }
    return (double)maxSum/k;
}

double findMaxAverageBySlidingWindow(vector<int>& nums, int k) {
    int n = nums.size();
    int windowSum = 0;
    for(int i = 0; i < k; ++i) {
        windowSum += nums[i];
    }
    int maxSum = windowSum;

    for(int j = k; j < n; ++j) {
        windowSum += nums[j];
        windowSum -= nums[j-k];
        maxSum = max(windowSum, maxSum);
    }
    return (double)maxSum/k;
}



int main() {
    
    vector<int> t1 = {1, 12, -5, -6, 50, 3};
    cout << findMaxAverage(t1, 4) << "\n";   // expected 12.75000
    cout << findMaxAverageBySlidingWindow(t1, 4) << "\n";

    vector<int> t2 = {5};
    cout << findMaxAverage(t2, 1) << "\n";   // expected 5.00000
    cout << findMaxAverageBySlidingWindow(t2, 1) << "\n";

    vector<int> t3 = {-1, -2, -3, -4};
    cout << findMaxAverage(t3, 2) << "\n";   // expected -1.50000
    cout << findMaxAverageBySlidingWindow(t3, 2) << "\n";

    return 0;
}