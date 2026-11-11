// Ninja is going for a training program for n days. 
// He can perform any of these activities: Running, Fighting, and Learning Practice. 
// Each activity has some point on each day. As Ninja wants to improve all his skills, 
// he can't do the same activity on two consecutive days. 
// Given a 2D matrix mat[][], where mat[i][0], mat[i][1], and mat[i][2] 
// represent the merit points for Running, Fighting, and Learning on the i-th day, 
// determine the maximum total merit points Ninja can achieve .

#include <iostream>
#include <vector>
using namespace std;

// ---------- 1. Recursion ----------
// State: (day, lastTask) where lastTask is the activity ALREADY performed
// on day+1 (fixed by the caller), so today's choice must differ from it.
// f(day, lastTask) = best total points from day 0 through "day",
//                     given today can't repeat "lastTask".
// base case day==0: pick whichever of the 3 tasks (!= lastTask) is best.
// answer = f(n-1, 3)   (3 = sentinel meaning "no constraint" on the last day)
int solveRec(int day, int lastTask, vector<vector<int>>& points) {
    if (day == 0) {
        int maxR = 0;
        for(int task = 0; task < 3; ++task) {
            if(task != lastTask) {
                maxR = max(maxR, points[0][task]);
            }
        }
        return maxR;
    }

    int maxR = 0;
    for (int task = 0; task < 3; task++) {
        if (lastTask != task) {
            int reward = points[day][task] + solveRec(day - 1, task, points);
            maxR = max(maxR, reward);
        }
    }
    return maxR;
}

int maxMeritRecursive(vector<vector<int>>& points) {
    // Number of days
    int n = points.size();
    return solveRec(n-1, 3, points);
}

// ---------- 2. Memoization (top-down) ----------
int solveMemo(int day, int lastTask, vector<vector<int>>& points, vector<vector<int>>& dp) {
    if(day == 0) {
        int maxR = 0;
        for(int task = 0; task < 3; ++task) {
            if(task != lastTask) {
                maxR = max(maxR, points[0][task]);
            }
        }
        return maxR;
    }
    if(dp[day][lastTask] != -1) return dp[day][lastTask];

    int maxR = 0;
    for (int task = 0; task < 3; task++) {
        if (lastTask != task) {
            int reward = points[day][task] + solveMemo(day - 1, task, points, dp);
            maxR = max(maxR, reward);
        }
    }
    return dp[day][lastTask] = maxR;
}

int maxMeritMemo(vector<vector<int>>& points) {
    int n = points.size();
    // day ranges 0..n-1 -> size n; lastTask ranges 0..3 (3 is the sentinel) -> size 4
    vector<vector<int>> dp(n, vector<int>(4, -1));   
    return solveMemo(n-1, 3, points, dp);
}

// ---------- 3. Tabulation (bottom-up) ----------
int maxMeritTabulation(vector<vector<int>>& points) {
    int n = points.size();
    vector<vector<int>> dp(n, vector<int>(4, 0));

    // day 0: for every possible lastTask (0,1,2,3), precompute the best choice
    // Base case: day 0
    dp[0][0] = max(points[0][1], points[0][2]);
    dp[0][1] = max(points[0][0], points[0][2]);
    dp[0][2] = max(points[0][0], points[0][1]);
    dp[0][3] = max({points[0][0], points[0][1], points[0][2]});
    
    for (int day = 1; day < n; day++) {
        for (int lastTask = 0; lastTask < 4; lastTask++) {
            int maxR = 0;
            for (int task = 0; task < 3; task++) {
                if (task != lastTask) {
                    maxR = max(maxR, points[day][task] + dp[day - 1][task]);
                }
            }
            dp[day][lastTask] = maxR;
        }
    }

    return dp[n - 1][3];
}

// ---------- 4. Space-optimized (only need the previous day's 4 values) ----------
int maxMeritOptimized(vector<vector<int>>& points) {
    int n = points.size();
    vector<int> prev(4, 0);   // prev[lastTask]: best total ending the day before, for each possible lastTask

    // day 0, precomputed for every possible lastTask (same as dp[0][lastTask] in tabulation)
    prev[0] = max(points[0][1], points[0][2]);
    prev[1] = max(points[0][0], points[0][2]);
    prev[2] = max(points[0][0], points[0][1]);
    prev[3] = max({points[0][0], points[0][1], points[0][2]});
    
    for (int day = 1; day < n; day++) {
        vector<int> cur(4, 0);
        for (int lastTask = 0; lastTask < 4; lastTask++) {
            int maxR = 0;
            for (int task = 0; task < 3; task++) {
                if (task != lastTask) {
                    maxR = max(maxR, points[day][task] + prev[task]);
                }
            }
            cur[lastTask] = maxR;
        }
        prev = cur;   // roll forward
    }

    return prev[3];
}

int main() {
    vector<vector<int>> points = {{1,2,5},{3,1,1},{3,3,3}};

    vector<vector<int>> p1 = points, p2 = points, p3 = points, p4 = points;

    cout << "points = [[1,2,5],[3,1,1],[3,3,3]]" << endl;
    cout << "Recursive:        " << maxMeritRecursive(p1) << endl;
    cout << "Memoization:      " << maxMeritMemo(p2) << endl;
    cout << "Tabulation:       " << maxMeritTabulation(p3) << endl;
    cout << "Space-optimized:  " << maxMeritOptimized(p4) << endl;

    return 0;
}

