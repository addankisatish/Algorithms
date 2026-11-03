#include<iostream>
#include<vector>
using namespace std;

int removeDuplicates(vector<int>& nums) {
    
    int i = 0;
    int index = 0;
    for(int i = 1; i < nums.size(); i++) {
        if (nums[i] == nums[i-1]) {
            continue;
        } else {
            index++;
            nums[index] = nums[i];
        }
    }
    return index+1;
}

