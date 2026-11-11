#include <iostream>
#include <queue>
#include <iomanip>
using namespace std;

class MedianOfStream
{
public:
    std::priority_queue<int> maxHeapForSmallNum;
    std::priority_queue<int, std::vector<int>, std::greater<int>> minHeapForLargeNum;
    
    MedianOfStream(){
        maxHeapForSmallNum = std::priority_queue<int>();
        minHeapForLargeNum = std::priority_queue<int, std::vector<int>, std::greater<int>>();
    }
    double InsertNum(int num)
    {
        if (maxHeapForSmallNum.empty() || num <= maxHeapForSmallNum.top())
            maxHeapForSmallNum.push(num);
        else
            minHeapForLargeNum.push(num);
        // either both the heaps will have equal number of elements or maxHeapForSmallNum will have one
        // more element than the minHeapForLargeNum
        if (maxHeapForSmallNum.size() > minHeapForLargeNum.size() + 1)
        {
            minHeapForLargeNum.push(maxHeapForSmallNum.top());
            maxHeapForSmallNum.pop();
        }
        else if (maxHeapForSmallNum.size() < minHeapForLargeNum.size())
        {
            maxHeapForSmallNum.push(minHeapForLargeNum.top());
            minHeapForLargeNum.pop();
        }
        return FindMedian();
    }
    double FindMedian()
    {
        if (maxHeapForSmallNum.size() == minHeapForLargeNum.size())
        {
            // we have even number of elements, take the average of middle two elements
            // we divide both numbers by 2.0 to ensure we add two floating point numbers
            return maxHeapForSmallNum.top() / 2.0 + minHeapForLargeNum.top() / 2.0;
        }
        // because maxHeapForSmallNum will have one more element than the minHeapForLargeNum
        return maxHeapForSmallNum.top();
    }
};

int main()
{
    MedianOfStream medianNum;
    std::vector<int> nums = {35, 22, 30, 25, 1};
    std::vector<int> numList{};
    for (int i = 0; i < nums.size(); i++)
    {
        numList.push_back(nums[i]);
        std::cout << "\tThe median for the given numbers is: "
                  << std::fixed << std::setprecision(1)
                  << medianNum.InsertNum(nums[i]) << std::endl;
        std::cout << std::string(100, '-') << std::endl;
    }
    return 0;
}