// We are given an input array, tasks, where tasks[i] = [state, end] represents the start and end times of 
// n tasks. Our goal is to schedule these tasks on machines given the following criteria:

// A machine can execute only one task at a time.
// A machine can begin executing a new task immediately after completing the previous one.
// An unlimited number of machines are available.

// Find the minimum number of machines required to complete these n tasks.

// Approach (min-heap of end times)

// Sort tasks by start time.
// Maintain a min-heap containing the end times of tasks currently assigned to a machine 
// (the heap's size at any moment equals the number of machines in use).
// For each task, in start-time order:
// If the machine that becomes free soonest (heap top) finishes at or before this task's start time, 
// that machine is free — pop it and reuse it (push the new end time in its place).
// Otherwise, no existing machine is free yet, so we need a new one — just push the new end time without 
// popping.
// The heap only grows when we truly need a new machine, and stays the same size on reuse, 
// so it never shrinks — meaning its size at the very end equals the maximum size it ever reached. 
// That final size is the answer.

#include <vector>
#include <queue>
#include <algorithm>
using namespace std;

class Solution {
public:
    int minMachines(vector<vector<int>>& tasks) {
        int n = tasks.size();
        if (n == 0) return 0;

        // Sort tasks by start time
        sort(tasks.begin(), tasks.end(),
             [](const vector<int>& a, const vector<int>& b) {
                 return a[0] < b[0];
             });

        // Min-heap of end times of currently "busy" machines
        priority_queue<int, vector<int>, greater<int>> endTimes;

        for (const auto& task : tasks) {
            int start = task[0];
            int end   = task[1];

            if (!endTimes.empty() && endTimes.top() <= start) {
                // Earliest-freeing machine is free by 'start' — reuse it
                endTimes.pop();
            }
            // Either way, this machine (reused or new) is now busy until 'end'
            endTimes.push(end);
        }

        // Heap size only grows when a new machine was needed, never shrinks,
        // so its final size is the max concurrent count = answer.
        return (int)endTimes.size();
    }
};