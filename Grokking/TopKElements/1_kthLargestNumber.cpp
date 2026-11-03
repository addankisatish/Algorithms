#include <iostream>
#include <vector>
#include <queue>
#include <sstream>
using namespace std;

int FindKthLargest(std::vector<int> &nums, int k)
{
    // Initialize an empty list
    std::priority_queue<int, std::vector<int>, std::greater<int>> minHeap;

    // Add first k elements to the list
    for (int i = 0; i < k; i++)
        minHeap.push(nums[i]);

    // Loop through the remaining elements in the 'nums' array
    for (int i = k; i < nums.size(); i++)
    {
        // Compare the current element with the minimum 
        // element (root) of the min-heap
        if (nums[i] > minHeap.top())
        {
            // Remove the smallest element
            minHeap.pop();
            // Add the current element
            minHeap.push(nums[i]);
        }
    }

    // The root of the heap has the Kth largest element
    return minHeap.top();
}

std::string PrintList(const std::vector<int>& values) {
    std::ostringstream output;
    output << "[";

    for (std::size_t i = 0; i < values.size(); ++i) {
        if (i > 0) {
            output << ", ";
        }
        output << values[i];
    }

    output << "]";
    return output.str();
}


// Driver code
int main()
{   
    std::vector<std::vector<int>> inputList = {
                    {1, 5, 12, 2, 11, 9, 7, 30, 20},
                    {5, 2, 9, -3, 7},
                    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
                    {1, 4, 6, 0, 2},
                    {3, 5, 2, 3, 8, 5, 3}
                };

    int kList[5] = {3, 1, 9, 1, 4};

    for (int i = 0; i < inputList.size(); i++)
    {
        std::cout << i + 1 << ".\tInput array: " << PrintList(inputList[i]) << std::endl;
        std::cout << "\tValue of k: " << kList[i] << std::endl;
        std::cout << "\tkth largest number: " << FindKthLargest(inputList[i], kList[i]) << std::endl;
        std::cout << std::string(100, '-') << std::endl;
    }
}