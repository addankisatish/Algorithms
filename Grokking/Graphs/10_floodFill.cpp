// You are given an image represented by a 2D integer grid.
// Each cell contains a color value.

// Given:

// sr = starting row
// sc = starting column
// color = new color

// Change the starting pixel and every 4-directionally connected pixel having the same original color to the new color.

/* *************
Example:

image:

1 1 1
1 1 0
1 0 1

sr = 1
sc = 1
color = 2

The starting cell (1,1) has color 1.

All connected 1s reachable from it should become 2.

Result:

2 2 2
2 2 0
2 0 1

Notice that the bottom-right 1 stays unchanged because it is not connected to the starting region.

*******************************/

#include <iostream>
#include <vector>
using namespace std;

void dfs(vector<vector<int>>& image,
         int row,
         int col,
         int oldColor,
         int newColor)
{
    int rows = image.size();
    int cols = image[0].size();

    // Boundary check
    if (row < 0 || row >= rows ||
        col < 0 || col >= cols)
    {
        return;
    }

    // We only continue through cells
    // having the original color.
    if (image[row][col] != oldColor)
        return;

    // Recolor current cell.
    image[row][col] = newColor;

    // Visit four neighbors.
    dfs(image, row + 1, col, oldColor, newColor); // down
    dfs(image, row - 1, col, oldColor, newColor); // up
    dfs(image, row, col + 1, oldColor, newColor); // right
    dfs(image, row, col - 1, oldColor, newColor); // left
}

vector<vector<int>> floodFill(vector<vector<int>>& image,
                              int sr,
                              int sc,
                              int color)
{
    if (image.empty())
        return image;

    int oldColor = image[sr][sc];

    // Important edge case.
    if (oldColor == color)
        return image;

    dfs(image, sr, sc, oldColor, color);

    return image;
}

void printImage(const vector<vector<int>>& image)
{
    for (const auto& row : image) {
        for (int value : row) {
            cout << value << " ";
        }

        cout << '\n';
    }
}

int main()
{
    vector<vector<int>> image = {
        {1, 1, 1},
        {1, 1, 0},
        {1, 0, 1}
    };

    int sr = 1;
    int sc = 1;
    int color = 2;

    floodFill(image, sr, sc, color);

    printImage(image);

    return 0;
}