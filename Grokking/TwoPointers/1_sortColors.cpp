#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

std::vector<int> SortColors(std::vector<int>& colors) {
    int low = 0;
    int mid = 0;
    int high = static_cast<int>(colors.size()) - 1;

    while (mid <= high) {
        if (colors[mid] == 0) {
            swap(colors[low], colors[mid]);
            low++;
            mid++;
        } else if (colors[mid] == 1) {
            mid++;
        } else {
            swap(colors[mid], colors[high]);
            high--;
        }
    }
    return colors;
}

string vectorToString(const vector<int>& v) {
    string result = "[";
    for (int i = 0; i < static_cast<int>(v.size()); i++) {
        if (i > 0) result += ", ";
        result += to_string(v[i]);
    }
    result += "]";
    return result;
}

int main() {
    vector<vector<int>> testCases = {
        {1, 2, 0},
        {0},
        {2, 2, 1, 1, 0, 0},
        {1, 0, 2, 1, 0, 2, 1},
        {2, 1, 0, 0, 1, 2, 2, 0, 1},
    };

    for (int i = 0; i < static_cast<int>(testCases.size()); i++) {
        vector<int> colors = testCases[i];
        vector<int> inputCopy = colors;
        SortColors(colors);
        cout << i + 1 << ".\tInput array: " << vectorToString(inputCopy) << endl;
        cout << "\tResult: " << vectorToString(colors) << endl;
        cout << string(100, '-') << endl;
    }

    return 0;
}