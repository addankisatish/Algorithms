/***********************************
 * Given an integer array, nums, shift its elements to the right by k positions. 
 * In other words, rotate the array to the right by k steps, where k is non-negative.
 * 
 * To achieve this rearrangement without extra space, the input array, nums, 
 * is reversed in three steps:
 * 
 * First, the entire array is reversed, placing the elements that must appear at the front 
 * into the correct region of the array but in reverse order. 
 * For example, if nums = [1, 2, 3, 4] and k = 2, then after the first reversal, nums becomes [4, 3, 2, 1], 
 * bringing the last two elements (3 and 4) to the front.

 * Next, the first k elements are reversed to correct their internal order, 
 * restoring them to the same relative sequence they originally had. 
 * Continuing the example, reversing the first two elements turns [4, 3, 2, 1] into [3, 4, 2, 1].

 * Finally, the remaining n - k elements are reversed so that the trailing portion of the array 
 * also regains its correct internal ordering. Reversing the last two elements produces [3, 4, 1, 2], 
 * which is the array rotated right by two steps.
 */

#include<iostream>
#include<vector>
using namespace std;

 // Reverse function using two pointers
void reverseVec(vector<int>& nums, int left, int right) {
    while (left < right) {
        // Swap elements at the two pointers
        int temp = nums[left];
        nums[left] = nums[right];
        nums[right] = temp;

        left += 1;     // move left pointer inward
        right -= 1;    // move right pointer inward
    }
}


// Rotate function using reverse method
void rotate(vector<int>& nums, int k) {
    int n = nums.size();
    k = k % n;  // Handle cases where k > n

    // Step 1: Reverse the entire array
    reverseVec(nums, 0, n - 1);

    // Step 2: Reverse the first k elements (these will move to the front)
    reverseVec(nums, 0, k - 1);

    // Step 3: Reverse the remaining elements (to fix their order)
    reverseVec(nums, k, n - 1);
}


// Driver code
int main() {
    vector<pair<vector<int>, int>> test_cases = {
        {{1, 2, 3, 4, 5}, 2},
        {{-35, -29, -7, 8, 6}, 3},
        {{1}, 5},
        {{10, 20, 30, 40, 50}, 7},
        {{0, 0, 0, 0}, 10},
        {{1, 2}, 1},
        {{2, 4, 6, 8, 10}, 0}
    };

    for (int i = 0; i < test_cases.size(); i++) {
        auto nums = test_cases[i].first;
        int k = test_cases[i].second;

        cout << i + 1 << ".\tInput:\n";
        cout << "\tnums = [";
        for (int j = 0; j < nums.size(); j++) {
            cout << nums[j] << (j + 1 < nums.size() ? ", " : "");
        }
        cout << "]\n";

        cout << "\tk = " << k << "\n";

        rotate(nums, k); // perform rotation

        cout << "\n\tOutput = [";
        for (int j = 0; j < nums.size(); j++) {
            cout << nums[j] << (j + 1 < nums.size() ? ", " : "");
        }
        cout << "]\n";

        cout << string(100, '-') << "\n";
    }

    return 0;
}