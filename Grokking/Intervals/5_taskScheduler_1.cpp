// LeetCode 621: Task Scheduler
// Given tasks (chars) and a cooldown period n between two same tasks,
// find the minimum number of time units (including idle slots) to finish all tasks.
//
// Approach: max-heap (by remaining count) + queue (tracks cooldown).
// At each time tick: run the most frequent available task (from heap),
// and release any task whose cooldown has expired back into the heap.

#include <iostream>
#include <vector>
#include <queue>
#include <unordered_map>
using namespace std;

int leastInterval(vector<char>& tasks, int n) {
    // Find the frequency of each task
    unordered_map<char, int> freqMap;
    for(char c : tasks) {
        freqMap[c]++;
    }

    // Step 2: max-heap of counts (we only care about counts for scheduling order)
    priority_queue<int> maxHeap;
    for(auto& [ch, count] : freqMap) {
        maxHeap.push(count);
    }

    // Step 3: queue holds {remainingCount, availableAtTime} for tasks on cooldown
    queue<pair<int, int>> coolDownQueue;

    int time = 0;

    while(!maxHeap.empty() || !coolDownQueue.empty()) {
        time++;
        if(!maxHeap.empty()) {
            int count = maxHeap.top();
            maxHeap.pop();
            count--;
            if(count > 0) {
                // becomes available again after cooldown of n units
                coolDownQueue.push({count, time+n});
            }
        }

        // Step 4: release any task whose cooldown just expired, back into the heap
        if(!coolDownQueue.empty() && coolDownQueue.front().second == time) {
            maxHeap.push(coolDownQueue.front().first);
            coolDownQueue.pop();
        }
    }
    return time;
}

int main() {
    vector<char> tasks1 = {'A','A','A','B','B','B'};
    cout << "Tasks: AAABBB, n=2 -> " << leastInterval(tasks1, 2) << "\n";
    // Expected: 8  (e.g. A B idle A B idle A B)

    vector<char> tasks2 = {'A','A','A','B','B','B'};
    cout << "Tasks: AAABBB, n=0 -> " << leastInterval(tasks2, 0) << "\n";
    // Expected: 6  (no cooldown needed, just run them back to back)

    vector<char> tasks3 = {'A','A','A','A','A','A','B','C','D','E','F','G'};
    cout << "Tasks: AAAAAA BCDEFG, n=2 -> " << leastInterval(tasks3, 2) << "\n";
    // Expected: 16  (A is the bottleneck; other tasks fill idle slots)

    return 0;
}