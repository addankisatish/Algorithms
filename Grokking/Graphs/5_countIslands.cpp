#include <iostream>
#include <vector>
using namespace std;

void dfs(int row, int col, int maxRows, int maxCols, 
         vector<vector<bool>>& visited, vector<vector<char>>& grid) {
    
    if(row < 0 || col < 0 || row >= maxRows || col >= maxCols) {
        return;
    }

    if(visited[row][col] == true) return;

    if(grid[row][col] != '1') return;

    visited[row][col] = true;
    dfs(row-1, col, maxRows, maxCols, visited, grid); // up
    dfs(row+1, col, maxRows, maxCols, visited, grid); // down
    dfs(row, col-1, maxRows, maxCols, visited, grid); // left
    dfs(row, col+1, maxRows, maxCols, visited, grid); // right
}

int numOfIslands(vector<vector<char>>& grid) {
    if (grid.empty())
        return 0;

    int rows = grid.size();
    int cols = grid[0].size();

    int islands = 0;
    vector<vector<bool>> visited(rows, vector<bool>(cols, false));

    for(int i = 0; i < rows; ++i) {
        for(int j = 0; j < cols; ++j) {
            if(grid[i][j] == '1' && visited[i][j] != true) {
                islands++;
                dfs(i, j, rows, cols, visited, grid);
            }
        }
    }
    return islands;
}

void dfs(vector<vector<char>>& grid, int row, int col) {
    int rows = grid.size();
    int cols = grid[0].size();

    // Check boundaries and whether this is land
    if (row < 0 || row >= rows ||
        col < 0 || col >= cols ||
        grid[row][col] != '1')
    {
        return;
    }

    // Mark current land cell as visited
    grid[row][col] = '0';

    // Visit all four neighboring cells
    dfs(grid, row + 1, col);   // Down
    dfs(grid, row - 1, col);   // Up
    dfs(grid, row, col + 1);   // Right
    dfs(grid, row, col - 1);   // Left
}

int numIslands(vector<vector<char>>& grid) {
    if (grid.empty())
        return 0;

    int rows = grid.size();
    int cols = grid[0].size();

    int islands = 0;

    for (int row = 0; row < rows; ++row) {
        for (int col = 0; col < cols; ++col) {
            if (grid[row][col] == '1') {
                
                // Found a new island
                ++islands;
                cout << islands << endl;

                // Mark the entire island as visited
                dfs(grid, row, col);
            }
        }
    }

    return islands;
}

int main() {
    vector<vector<char>> grid = {
        {'1', '1', '0', '0', '0'},
        {'1', '1', '0', '0', '0'},
        {'0', '0', '1', '0', '0'},
        {'0', '0', '0', '1', '1'}
    };

    //cout << "Number of Islands: " << numIslands(grid) << '\n';

    cout << "Islands: " << numOfIslands(grid) << endl;

    return 0;
}