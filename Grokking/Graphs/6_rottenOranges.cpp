/***************

You are given an m × n grid where:

0 = empty cell
1 = fresh orange
2 = rotten orange

Every minute, a rotten orange makes its up, down, left, and right adjacent fresh oranges rotten.

Return the minimum number of minutes required for all fresh oranges to become rotten.

If some fresh orange can never become rotten, return -1.

*/

#include <iostream>
#include <vector>
#include <queue>
using namespace std;

int orangesRotting(vector<vector<int>>& grid)
{
    if (grid.empty())
        return 0;

    int rows = grid.size();
    int cols = grid[0].size();

    queue<pair<int, int>> q;

    int fresh = 0;

    // Step 1:
    // Find all initially rotten oranges
    // and count all fresh oranges.
    for (int row = 0; row < rows; ++row) {

        for (int col = 0; col < cols; ++col) {

            if (grid[row][col] == 2) {
                q.push({row, col});
            }
            else if (grid[row][col] == 1) {
                ++fresh;
            }
        }
    }

    // If there are no fresh oranges,
    // no time is required.
    if (fresh == 0)
        return 0;

    int directions[4][2] = {
        {-1, 0},  // up
        { 1, 0},  // down
        { 0,-1},  // left
        { 0, 1}   // right
    };

    int minutes = 0;

    // Step 2: Multi-source BFS
    while (!q.empty() && fresh > 0) {
        int levelSize = q.size();

        // Process all oranges that are rotten
        // at the current minute.
        for (int i = 0; i < levelSize; ++i) {
            int row = q.front().first;
            int col = q.front().second;
            q.pop();
            
            for (auto& dir : directions) {
                int newRow = row + dir[0];
                int newCol = col + dir[1];

                // Check boundaries
                if (newRow < 0 || newRow >= rows ||
                    newCol < 0 || newCol >= cols)
                {
                    continue;
                }

                // We only infect fresh oranges.
                if (grid[newRow][newCol] != 1)
                    continue;

                // Fresh orange becomes rotten.
                grid[newRow][newCol] = 2;

                --fresh;

                // This orange spreads in the next minute.
                q.push({newRow, newCol});
            }
        }

        ++minutes;
    }

    // If fresh oranges remain, they were unreachable.
    if (fresh > 0)
        return -1;

    return minutes;
}

int main()
{
    vector<vector<int>> grid = {
        {2, 1, 1},
        {1, 1, 0},
        {0, 1, 1}
    };

    cout << "Minutes required: "
         << orangesRotting(grid)
         << '\n';

    return 0;
}