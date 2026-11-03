// Understand how to insert a new interval into a sorted list of non-overlapping intervals. 
// Learn to merge overlapping intervals effectively and return an updated sorted list without overlaps.

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

vector<vector<int>> insertInterval(vector<vector<int>> intervals, vector<int> newInterval) {
    vector<vector<int>> output;
    int i = 0;

    // Add all intervals that come before new_interval
    while (i < intervals.size() && intervals[i][0] < newInterval[0]) {
        output.push_back(intervals[i]);
        i++;
    }

    // Insert or merge new_interval
    if (output.empty() || output.back()[1] < newInterval[0]) {
        output.push_back(newInterval);
    } else {
        output.back()[1] = max(output.back()[1], newInterval[1]);
    }

    // Process the rest of the intervals
    while (i < intervals.size()) {
        if (output.back()[1] < intervals[i][0]) {
            output.push_back(intervals[i]);
        } else {
            output.back()[1] = max(output.back()[1], intervals[i][1]);
        }
        i++;
    }

    return output;
}

int main() {
    vector<vector<int>> newIntervals = {
        {5, 7}, {8, 9}, {10, 12}, {1, 3}, {1, 10}
    };

    vector<vector<vector<int>>> existingIntervals = {
        {{1, 2}, {3, 5}, {6, 8}},
        {{1, 3}, {5, 7}, {10, 12}},
        {{8, 10}, {12, 15}},
        {{5, 7}, {8, 9}},
        {{3, 5}}
    };

    for (int i = 0; i < newIntervals.size(); ++i) {
        cout << i + 1 << ".\tExisting intervals: ";
        for (auto& interval : existingIntervals[i]) {
            cout << "[" << interval[0] << ", " << interval[1] << "] ";
        }
        cout << "\n\tNew interval: [" << newIntervals[i][0] << ", " << newIntervals[i][1] << "]" << endl;

        vector<vector<int>> output = insertInterval(existingIntervals[i], newIntervals[i]);

        cout << "\tUpdated intervals: ";
        for (auto& interval : output) {
            cout << "[" << interval[0] << ", " << interval[1] << "] ";
        }
        cout << endl << string(100, '-') << endl;
    }

    return 0;
}