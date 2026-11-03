#include <iostream>
#include <vector>
#include <tuple>
#include <queue>
using namespace std;

int KSmallestNumber(std::vector<std::vector<int>> list, int k){

    // Min-heap of (value, listIndex, elementIndex)
    priority_queue<tuple<int, int, int>, vector<tuple<int, int, int>>, greater<tuple<int, int, int>>> minHeap;
 
    // Seed the heap with the first element of every non-empty list.
    for (int i = 0; i < (int)list.size(); i++) {
        if (!list[i].empty()) {
            minHeap.push({list[i][0], i, 0});
        }
    }
    
    if (minHeap.empty()) {
        return 0;
    }
    
    int count = 0;
    int lastVal = 0;
    while (!minHeap.empty()) {
        auto [val, listIdx, elemIdx] = minHeap.top();
        minHeap.pop();
        count++;
        lastVal = val;
 
        if (count == k) {
            return val;
        }
 
        // Push the next element from the same list, if it exists.
        if (elemIdx + 1 < (int)list[listIdx].size()) {
            minHeap.push({list[listIdx][elemIdx + 1], listIdx, elemIdx + 1});
        }
    }
 
    // k was larger than the total number of elements across all lists.
    return lastVal;
}