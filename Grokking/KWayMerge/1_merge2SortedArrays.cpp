#include <iostream>
#include <string>
#include <vector>

std::vector<int> mergeSortedArray(std::vector<int> &nums1, int m, std::vector<int> &nums2, int n){
    int p1 = m - 1;  
    int p2 = n - 1;

    for(int p = n + m - 1; p >-1 ; p--){
        if (p2 < 0){
            break; 
        }
        
        if (p1 >= 0 && nums1[p1] > nums2[p2]){
            nums1[p] = nums1[p1];
            p1 -= 1;
        }
        else{
            nums1[p] = nums2[p2];
            p2 -= 1;
        }
    }
    return nums1;
}

std::string arr_to_string(std::vector<int> &arr){
    std::string out = "[";
    for ( int i =0;  i < arr.size(); i++){
            out += std::to_string(arr[i]) + ", ";
    }
    out.pop_back(); // Removing the null character from the std::string
    out.pop_back(); // Removing the extra , from the end of the std::string
    out+= "]";
    return out;
}


int main() {
  // your code goes here
    std::vector<int> m = {9, 2, 3, 1, 8};
    std::vector <int> n = {6, 1, 4, 2, 1};
    std::vector<std::vector<int>> nums1 = {{23, 33, 35, 41, 44, 47, 56, 91, 105, 0, 0, 0, 0, 0, 0}, {1, 2, 0}, {1, 1, 1, 0, 0, 0, 0}, {6, 0, 0}, {12, 34, 45, 56, 67, 78, 89, 99, 0}};
    std::vector<std::vector<int>> nums2 = {{32, 49, 50, 51, 61, 99}, {7}, {1, 2, 3, 4}, {-99, -45}, {100}};
    int k = 1;
    for (int i = 0;  i < m.size() ; i++){
        std::cout << k << ".\tnums1: " << arr_to_string(nums1[i])<< ", m: "<< m[i] << std::endl;
        std::cout << "\tnums2: "<< arr_to_string(nums2[i]) << ", n: " << n[i] << std::endl;
        std::vector<int> result = mergeSortedArray(nums1[i], m[i], nums2[i], n[i]);
        std::cout<<std::endl;
        std::cout<<"\tMerged list: "<<std::endl;
        std::cout<<"\t"<<arr_to_string(result);
        std::cout<<"\n"<< std::string(100, '-') << "\n";
        k += 1;
    }
  return 0;
}