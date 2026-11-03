#include <iostream>
#include <vector>
using namespace std;

vector<int> productExceptSelf(vector<int>& nums) {
    int n = nums.size();
    vector<int> answer(n, 1);

    // Left pass
    int leftProduct = 1;
    for(int i = 0; i < n; i++) {
        answer[i] = leftProduct;
        leftProduct = leftProduct * nums[i];
    }

    // Right pass
    int rightProduct = 1;
    for(int i = n-1; i>= 0; i--) {
        answer[i] = answer[i] * rightProduct;
        rightProduct = rightProduct * nums[i];
    }

    return answer;
}

int main() {
    vector<int> nums = {1, 2, 3, 4};
    vector<int> result = productExceptSelf(nums);

    for (int x : result) cout << x << " ";
    // Output: 24 12 8 6
    return 0;
}