// There are some spherical balloons taped onto a flat wall that represents the XY-plane. 
// The balloons are represented as a 2D integer array points where points[i] = [x_start, x_end] denotes a balloon 
// whose horizontal diameter stretches between x_start and x_end. You do not know the exact y-coordinates of the balloons.

// Arrows can be shot up directly vertically (in the positive y-direction) from different points along the x-axis. 
// A balloon with x_start and x_end is burst by an arrow shot at x if x_start <= x <= x_end. 
// There is no limit to the number of arrows that can be shot. 
// A shot arrow keeps traveling up infinitely, bursting any balloons in its path.

// Given the array points, return the minimum number of arrows that must be shot to burst all the balloons.

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

class Solution {
public:
    int findMinArrowShots(vector<vector<int>>& points) {
        if (points.empty()) return 0;

        // Sort balloons by their end coordinate
        sort(points.begin(), points.end(),
             [](const vector<int>& a, const vector<int>& b) {
                 return a[1] < b[1];
             });

        int arrows = 1;
        long long arrowPos = points[0][1];   // shoot at the end of the first balloon

        for (size_t i = 1; i < points.size(); ++i) {
            // If this balloon starts after the current arrow, we need a new arrow
            if (points[i][0] > arrowPos) {
                ++arrows;
                arrowPos = points[i][1];
            }
        }
        return arrows;
    }
};

int main() {
    Solution sol;

    vector<vector<int>> p1 = {{10,16},{2,8},{1,6},{7,12}};
    vector<vector<int>> p2 = {{1,2},{3,4},{5,6},{7,8}};
    vector<vector<int>> p3 = {{1,2},{2,3},{3,4},{4,5}};

    cout << sol.findMinArrowShots(p1) << endl;  // 2
    cout << sol.findMinArrowShots(p2) << endl;  // 4
    cout << sol.findMinArrowShots(p3) << endl;  // 2

    return 0;
}