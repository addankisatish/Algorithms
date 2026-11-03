// You are given a positive integer, days, which represents the total number of days an employee is available for work, 
// starting from day1. You are also given a 2D array, meetings, where each entry meetings[i] = [start, end]
// indicates that a meeting is scheduled from day start to day end (both inclusive).

// Your task is to count the days when the employee is available for work but has no scheduled meetings.

#include <iostream>
#include <algorithm>
#include <vector>
using namespace std;

int CountDays(int days, vector<vector<int>>& meetings) {
    // Sort the meetings based on their start time to process them in order
    sort(meetings.begin(), meetings.end());

    // Initialize a variable with 0 to count the number of days when the employee has meetings scheduled
    int occupied = 0;
    
    // Initialize two variables with the first meeting’s start and end times
    int start = meetings[0][0], end = meetings[0][1];

    // Iterate through the remaining meetings
    for (int i = 1; i < meetings.size(); i++) {
        // If a meeting overlaps with the current merged meeting
        if (meetings[i][0] <= end) {
            // Extend the end time to merge it
            end = max(end, meetings[i][1]);
        }
        else {
            // Add the days of the merged meeting
            occupied += (end - start + 1);
            
            // Update start and end for the next interval
            start = meetings[i][0];
            end = meetings[i][1];
        }
    }

    // Add the days of the last merged meeting
    occupied += (end - start + 1);

    // Return the free days
    return days - occupied;
}

// Driver code
int main() {
    
    vector<int> inputDays = {12, 6, 100000, 3136, 786};
    
    vector<vector<vector<int>>> inputMeetings = {
        {{5, 6}, {9, 11}, {1, 3}},
        {{2, 4}, {5, 5}},
        {{1,100000}},
        {{361, 570}, {420, 1225}, {72, 144}, {987, 1444}},
        {{1, 2}, {3, 4}, {5, 6}, {7, 8}, {9, 10}, {11, 12}}
    };
    
    for (int i = 0; i < inputDays.size(); ++i) {
        cout << i + 1 << ".\tdays: " << inputDays[i] << endl;
        cout << "\tmeetings: [";
        for (int j = 0; j < inputMeetings[i].size(); ++j){
            cout << "[" << inputMeetings[i][j][0] << ", " << inputMeetings[i][j][1] << "]";
            if (j < inputMeetings[i].size() - 1)
                cout << ", ";
        }
        cout << "]\n\n";
        
        cout << "\tNumber of free days: " << CountDays(inputDays[i], inputMeetings[i]) << endl;
        cout << string(100, '-') << endl;
    }

    return 0;
}