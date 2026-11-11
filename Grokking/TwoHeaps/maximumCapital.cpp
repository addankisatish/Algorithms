// An investor is looking to maximize their capital by undertaking a set of profitable projects. 
// Due to limited time and resources, they can complete at most k distinct projects.

// There are n available projects. Each project i has:
// A profit of profits[i] earned upon completion.
// A minimum capital requirement of capital[i] needed to start the project.
// The investor starts with an initial capital of c. After completing a project, 
// its profit is immediately added to the investor's current capital.

// The goal is to choose up to k different projects in a way that maximizes the investor’s final capital. 
// Return the maximum capital achievable after completing these projects.

#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
using namespace std;

// Returns the maximum capital achievable after completing at most k projects.
// It is guaranteed that the answer fits within a 32-bit signed integer.
int maximizeCapital(int k, int c, vector<int>& profits, vector<int>& capitals) {
    int n = profits.size();

    // Pair up (capital requirement, profit) and sort by capital ascending.
    vector<pair<int, int>> projects(n);
    for (int i = 0; i < n; i++) {
        projects[i] = { capitals[i], profits[i] };
    }
    std::sort(projects.begin(), projects.end(),
         [](const pair<int,int>& a, const pair<int,int>& b) {
             return a.first < b.first;
         });

    // Max-heap of profits for all currently affordable projects.
    priority_queue<int> available;

    int idx = 0; // pointer into projects (sorted by capital)

    for (int round = 0; round < k; round++) {
        // Unlock every project whose capital requirement we can now afford.
        while (idx < n && projects[idx].first <= c) {
            available.push(projects[idx].second);
            idx++;
        }

        // No affordable project left -> can't do more projects.
        if (available.empty()) break;

        // Greedily take the most profitable affordable project.
        c += available.top();
        available.pop();
    }

    return c;
}

int main() {
    int k = 3;
    int c = 1;
    vector<int> profits  = {3, 5, 7, 6};
    vector<int> capitals = {1, 2, 3, 5};

    int result = maximizeCapital(k, c, profits, capitals);
    cout << "Maximum capital: " << result << endl; // Expected: 17

    return 0;
}
