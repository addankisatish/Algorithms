// We are given an input array of meeting time intervals, intervals, where each interval has a start time and an end time.
// Your task is to find the minimum number of meeting rooms required to hold these meetings.

// Solution summary
// To recap, the solution to this problem can be divided into the following four parts:

// We sort the meeting intervals based on their start times.
// We maintain a min-heap and insert the end time of the first meeting.
// For each meeting, we check the following:
//      If the minimum end time is less than or equal to the start time of a new meeting, then a room is available.
//      If a meeting room is unavailable, a new room is allocated for the meeting.
// The size of the heap after all meetings have been processed is equal to the minimum number of rooms 
// required to accommodate all meetings.

#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>

int FindSets(std::vector<std::vector<int>>& intervals) {
    if (intervals.empty()) {
        return 0;
    }

    // Meetings are sorted according to their start time
    std::sort(intervals.begin(), intervals.end(), [](const std::vector<int>& a, const std::vector<int>& b) {
        return a[0] < b[0];
    });

    // Initialize a new heap and add the ending time of the first meeting to the heap
    std::priority_queue<int, std::vector<int>, std::greater<int>> endTimesHeap;

    // Add the end time of the first meeting to the heap
    endTimesHeap.push(intervals[0][1]);

    for (int i = 1; i < intervals.size(); i++) {
        // Check if the minimum element of the heap (i.e., the earliest ending meeting) is free
        if (intervals[i][0] >= endTimesHeap.top()) {
            // If the room is free, extract the earliest ending meeting and add the ending time of the current meeting
            endTimesHeap.pop();
        }
        // Add the end time of the current meeting to the heap
        endTimesHeap.push(intervals[i][1]);
    }

    // The size of the heap tells us the number of rooms allocated
    return endTimesHeap.size();
}

int main() {
    std::vector<std::vector<std::vector<int>>> scheduleMeetings = {
        {{0, 10}, {2, 10}, {11, 30}},
        {{3, 7}, {2, 12}, {10, 20}, {8, 24}},
        {{1, 9}, {5, 8}, {4, 14}, {3, 10}, {11, 25}},
        {{1, 4}, {3, 8}, {8, 11}, {3, 17}, {9, 15}, {16, 18}},
        {{4, 12}, {5, 11}, {4, 9}, {2, 12}, {9, 22}}
    };

    for (int i = 0; i < scheduleMeetings.size(); i++) {
        std::cout << (i + 1) << ".\tScheduled meetings: ";
        for (const auto& meeting : scheduleMeetings[i]) {
            std::cout << "[" << meeting[0] << ", " << meeting[1] << "] ";
        }
        std::cout << std::endl;

        std::cout << "\tRooms required: " << FindSets(scheduleMeetings[i]) << std::endl;
        std::cout << std::string(100, '-') << std::endl;
    }

    return 0;
}