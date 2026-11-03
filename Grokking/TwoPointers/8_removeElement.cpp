#include<iostream>
#include<vector>
using namespace std;

int removeElement(vector<int>& nums, int val) {
    int resultIndex = 0;
    for(int i = 0; i < nums.size(); i++) {
        if(nums[i] != val) {
            nums[resultIndex] = nums[i];
            resultIndex++;
        }
    }
    for(int i = resultIndex; i < nums.size(); i++) {
        nums[i] = val;
    }
    return resultIndex;
}

// Driver code
int main() {
    vector<vector<int>> nums_arr = {
        {5, 8, 8, 5, 3},
        {50, 49, 48, 47, 46, 45},
        {0, 0, 0, 0, 1, 0, 0, 0, 0},
        {10, 20, 30, 40, 50},
        {0, 50}
    };

    vector<int> val_arr = {5, 48, 0, 25, 0};

    for (int i = 0; i < nums_arr.size(); i++) {
        cout << i + 1 << ".\tnums: [";
        for (int j = 0; j < nums_arr[i].size(); j++) {
            cout << nums_arr[i][j];
            if (j != nums_arr[i].size() - 1)
                cout << ", ";
        }
        cout << "]" << endl;

        cout << "\tval: " << val_arr[i] << endl;
        cout << "\tk: " << removeElement(nums_arr[i], val_arr[i]) << endl;

        cout << i + 1 << ".\tnums: [";
        for (int j = 0; j < nums_arr[i].size(); j++) {
            cout << nums_arr[i][j];
            if (j != nums_arr[i].size() - 1)
                cout << ", ";
        }
        cout << "]" << endl;

        cout << string(100, '-') << endl;
    }

    return 0;
}