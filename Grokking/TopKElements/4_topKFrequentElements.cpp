/*
 * Given an array of integers, arr, and an integer, k, return the k most frequent elements. 
 * 
 * The intuition behind this approach lies in using a min-heap. The key idea is to maintain the top k
 * elements in the min-heap based on their frequency. 
 * Initially, a frequency map is created to count the occurrences of each element. 
 * Then, we use a min-heap, which keeps elements ordered based on frequency. At first, up to k, 
 * elements are added to the min-heap. When the size exceeds k, and the current element has a 
 * higher frequency than the top of the heap, we replace the least common element from the heap 
 * (top of the min-heap) with the current element. This ensures that only the most frequent k 
 * elements remain in the min-heap. 
 * By the end of the process, the min-heap contains exactly the k most frequent elements.
 *
 */

#include <iostream>
#include <vector>
#include <map>
#include <queue>
#include <sstream>
using namespace std;

class MyComparator {
  public:
    bool operator()(std::pair < int, int > & p1, std::pair < int, int > & p2) {
      return (p1.first > p2.first);
    }
};

std::vector<int> TopKFrequent(std::vector<int>& arr, int k) {
  // find the frequency of each number
  std::map<int, int> numFrequencyMap;
  for (int num = 0; num < arr.size(); num++) {
    numFrequencyMap[arr[num]] = numFrequencyMap[arr[num]] + 1;
  }
  typedef std::pair<int, int> pi;
  priority_queue < pi, std::vector<pi> , MyComparator > topKElements;

  // go through all numbers of the numFrequencyMap
  // and push them in the topKElements, which will have
  // top k frequent numbers. If the heap size is more than k,
  // we remove the smallest(top) number
  for (auto & it: numFrequencyMap) {
    topKElements.push(std::make_pair(it.second, it.first));
    if (topKElements.size() > k) {
       topKElements.pop();
    }
  }

  // create a list of top k numbers
  std::vector < int > topNumbers = {};
  while  (topKElements.size() > 0) {
    std::pair<int, int> p = topKElements.top();
    topKElements.pop();
    topNumbers.push_back(p.second);
  }
  return topNumbers;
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
int main() {
    std::vector<std::vector<int>> arr = {{1, 3, 5, 12, 11, 12, 11, 12, 5}, {1, 3, 5, 14, 18, 14, 5},
           {2, 3, 4, 5, 6, 7, 7}, {9, 8, 7, 6, 6, 5, 4, 3, 2, 1}, 
           {2, 4, 3, 2, 3, 4, 5, 4, 4, 4}, {1, 1, 1, 1, 1, 1}, {2, 3}};
    std::vector<int> k = {3, 2, 1, 1, 3, 1, 2};
    for (int i=0 ;i <  k.size();i++){
        std::cout<<i+1<< ". \t Input: ("<< PrintList(arr[i])<< ", "<< k[i]<< ")"<<std::endl;
        std::cout<<"\t Top "<< k[i]<< " frequent Elements: "<<
              PrintList(TopKFrequent(arr[i], k[i]))<<std::endl;
        std::cout<<std::string(100,'-')<<std::endl;
    }
}

