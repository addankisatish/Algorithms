#include <iostream>
#include <vector>
#include <queue>
using namespace std;

class KthLargest {
private:
    priority_queue<int, vector<int>, greater<int>> minHeap;  // min-heap, holds k largest so far
    int k;

public:
    KthLargest(int k, vector<int>& nums) {
        this->k = k;
        for (int num : nums) {
            add(num);   // reuse add() logic to build initial heap correctly
        }
    }

    int add(int val) {
        minHeap.push(val);
        if ((int)minHeap.size() > k) {
            minHeap.pop();   // remove smallest, keep only the k largest
        }
        return minHeap.top();
    }
};

int main() {
    vector<int> nums = {4, 5, 8, 2};
    KthLargest kthLargest(3, nums);

    cout << kthLargest.add(3) << endl;   // returns 4
    cout << kthLargest.add(5) << endl;   // returns 5
    cout << kthLargest.add(10) << endl;  // returns 5
    cout << kthLargest.add(9) << endl;   // returns 8
    cout << kthLargest.add(4) << endl;   // returns 8

    return 0;
}