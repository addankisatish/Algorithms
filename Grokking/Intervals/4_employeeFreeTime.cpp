#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct Interval {
    int start, end;
    Interval(int s, int e) : start(s), end(e) {}
};

vector<Interval> employeeFreeTime(vector<vector<Interval>>& schedule) {
    vector<Interval> allIntervals;

    // Step 1: Flatten all employees' intervals into one list
    for (auto& employee : schedule) {
        for (auto& interval : employee) {
            allIntervals.push_back(interval);
        }
    }

    // Step 2: Sort by start time
    sort(allIntervals.begin(), allIntervals.end(),
         [](const Interval& a, const Interval& b) {
             return a.start < b.start;
         });

    // Step 3: Merge overlapping intervals
    vector<Interval> merged;
    for (auto& iv : allIntervals) {
        if (!merged.empty() && iv.start <= merged.back().end) {
            merged.back().end = max(merged.back().end, iv.end);
        } else {
            merged.push_back(iv);
        }
    }

    // Step 4: Gaps between merged intervals = free time
    vector<Interval> result;
    for (size_t i = 1; i < merged.size(); i++) {
        if (merged[i - 1].end < merged[i].start) {
            result.push_back(Interval(merged[i - 1].end, merged[i].start));
        }
    }

    return result;
}

int main() {
    // Example: 3 employees, each with a list of working intervals
    vector<vector<Interval>> schedule = {
        { Interval(1, 3), Interval(6, 7) },
        { Interval(2, 4) },
        { Interval(2, 5), Interval(9, 12) }
    };

    vector<Interval> freeTime = employeeFreeTime(schedule);

    cout << "Common free time intervals:\n";
    for (auto& iv : freeTime) {
        cout << "[" << iv.start << ", " << iv.end << "]\n";
    }

    return 0;
}