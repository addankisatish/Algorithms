// We are given an array of closed intervals called intervals, 
// where each interval has a start time and an end time and is represented as 
// intervals[i] = [starti, endi]. 
// Your task is to merge all the overlapping intervals and return an array of the 
// resulting non-overlapping intervals that cover all the intervals in the input.

#include <iostream>
#include <vector>
#include <algorithm>
#include <string>
using namespace std;

vector<vector<int>> MergeIntervals(vector<vector<int>> intervals) {
    // Sort the intervals by starting time
    std::sort(intervals.begin(), intervals.end(), [](const vector<int>& a, const vector<int>& b) { 
        return a[0] <= b[0];
    });

    // Push the first interval
    vector<vector<int>> result;
    result.push_back(intervals[0]);

    for (size_t i = 1; i < intervals.size(); ++i) {
        if(intervals[i][0] <= result.back()[1]) {
            result.back()[1] = std::max(result.back()[1], intervals[i][1]);
        } else {
            result.push_back(intervals[i]);
        }
    }
    return result;
}

// Helper function to print 2D intervals
void print_intervals(const vector<vector<int>>& intervals) {
    cout << "[";
    for (size_t i = 0; i < intervals.size(); ++i) {
        cout << "[" << intervals[i][0] << ", " << intervals[i][1] << "]";
        if (i != intervals.size() - 1)
            cout << ", ";
    }
    cout << "]";
}

int main() {
    vector<vector<vector<int>>> all_intervals = {
        {{3, 7}, {1, 5}, {4, 6}},
        {{1, 5}, {6, 8}, {4, 6}, {11, 15}},
        {{3, 7}, {10, 12}, {6, 8}, {11, 15}},
        {{1, 5}},
        {{1, 9}, {4, 4}, {3, 8}},
        {{1, 2}, {8, 8}, {3, 4}},
        {{1, 5}, {1, 3}},
        {{1, 5}, {6, 9}},
        {{0, 0}, {1, 18}, {1, 3}}
    };

    for (size_t i = 0; i < all_intervals.size(); ++i) {
        cout << (i + 1) << ".\tIntervals to merge: ";
        print_intervals(all_intervals[i]);
        cout << endl;

        vector<vector<int>> result = MergeIntervals(all_intervals[i]);

        cout << "\tMerged intervals:\t";
        print_intervals(result);
        cout << endl;

        cout << string(100, '-') << endl;
    }

    return 0;
}
