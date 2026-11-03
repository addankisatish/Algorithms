#include <iostream>
#include <vector>
#include <queue>
using namespace std;

class KthLargest {
public:
    std::priority_queue<int, std::vector<int>, std::greater<int>> topKHeap;
    int k;

    // Constructor to initialize heap and add values in it
    KthLargest(int k, std::vector<int>& nums) {
        this->k = k;

        for (int element : nums) {
            Add(element);
        }
    }

    // Adds element in the heap and return the Kth largest
    int Add(int val) {
        if (topKHeap.size() < k) {
            topKHeap.push(val);
        } else if (val > topKHeap.top()) {
            topKHeap.pop();
            topKHeap.push(val);
        }

        return topKHeap.top();
    }
};

void printArray(std::vector<int>& arr) {
    std::cout << "[";
    for (int i = 0; i < arr.size(); i++) {
        std::cout << arr[i];
        if (i != arr.size() - 1) {
            std::cout << ", ";
        }
    }
    std::cout << "]";
}

int main() {
    std::vector<int> nums = {3, 6, 9, 10};
    std::vector<int> temp = {3, 6, 9, 10};
    std::cout << "Initial stream: ";
    printArray(nums);
    std::cout << "\nk: " << 3 << std::endl;
    KthLargest kLargest(3, nums);
    std::vector<int> val = {4, 7, 10, 8, 15};
    for (int i = 0; i < val.size(); i++) {
        std::cout << "\tAdding a new number " << val[i] << " to the stream" << std::endl;
        temp.push_back(val[i]);
        std::cout << "\tNumber stream: ";
        printArray(temp);
        std::cout << std::endl;
        std::cout << "\tKth largest element in the stream: " << kLargest.Add(val[i]) << std::endl;
        std::cout << std::string(100, '-') << std::endl;
    }

    return 0;
}