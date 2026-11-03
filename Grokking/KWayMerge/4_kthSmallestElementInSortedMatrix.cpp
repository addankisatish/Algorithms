#include <iostream>
#include <vector>
#include <queue>
#include <sstream>

#include <bits/stdc++.h>

int KSmallestNumber(std::vector<std::vector<int>>& matrix, int k) {
    // storing the number of rows in the matrix to use it in a loop later
    int rowCount = matrix.size();
    // declaring a minHeap to keep track of smallest elements
    std::priority_queue<std::vector<int>, std::vector<std::vector<int>>, std::greater<std::vector<int>>> minHeap;
        
    for (int i = 0; i < std::min(rowCount, k); ++i) {
        // pushing the first element of each row onto the minHeap
        // The push() method pushes an element into an existing heap
        // in such a way that the heap property is maintained.
        minHeap.push({matrix[i][0], i, 0});
    }
        
    
    int numbersChecked = 0;
    int smallestElement = 0;
    // iterating over the elements pushed in our minHeap
    while (!minHeap.empty()) {
        // get the smallest number from top of heap and its corresponding row and column
        std::vector<int> curr = minHeap.top();
        minHeap.pop();
        smallestElement = curr[0];
        int rowIndex = curr[1];
        int colIndex = curr[2];
        numbersChecked++;
        // when numbersChecked equals k, we'll return smallest_element
        if (numbersChecked == k) {
            break;
        }
        // if the current element has a next element in its row,
        // add the next element of that row to the minHeap
        if (colIndex + 1 < matrix[rowIndex].size()) {
            minHeap.push({matrix[rowIndex][colIndex + 1], rowIndex, colIndex + 1});
        }
    }
    // return the Kth smallest number found in the matrix
    return smallestElement;
}

std::string Print2dMatrix(const std::vector<std::vector<int>>& matrix) {
    std::ostringstream oss;
    oss << "[";
    for (size_t row = 0; row < matrix.size(); row++) {
        oss << "[";
        for (size_t col = 0; col < matrix[row].size(); col++) {
            oss << matrix[row][col];
            if (col + 1 < matrix[row].size()) oss << ", ";
        }
        oss << "]";
        if (row + 1 < matrix.size()) oss << ", ";
    }
    oss << "]";
    return oss.str();
}

// Driver code
int main(){
// multiple inputs for efficient results
    std::vector<std::vector<std::vector<int>>> matrix ={
            {{2, 6, 8}, 
            {3, 7, 10}, 
            {5, 8, 11}}, 
           
            {{1, 2, 3}, 
            {4, 5, 6}, 
            {7, 8, 9}},
               
            {{5}},
            
            {{2, 5, 7, 9, 10},
            {4, 6, 8, 12, 14},
            {11, 13, 16, 18, 20},
            {15, 17, 21, 24, 26},
            {19, 22, 23, 25, 28}},

            {{3, 5, 7, 9, 11, 13},
            {6, 8, 10, 12, 14, 16},
            {15, 17, 19, 21, 23, 25},
            {18, 20, 22, 24, 26, 28},
            {27, 29, 31, 33, 35, 37},
            {30, 32, 34, 36, 38, 40}}
             };

    std::vector<int> k = {3, 4, 1, 10, 15};
    // loop to execute till the length of matrix k
    for (int i=0; i< k.size(); i++){
        std::cout<<i+1<< ".\tInput matrix: "<< Print2dMatrix(matrix[i])<<std::endl;
        std::cout<<"\tK = "<<k[i]<<std::endl;
        std::cout<<"\tKth smallest number in the matrix is: "<<KSmallestNumber(matrix[i], k[i])<<std::endl;
        std::cout<< std::string(100, '-') << "\n";
    }
}