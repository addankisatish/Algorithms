#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>
using namespace std;

class Solution {
    int rows, cols;

    // Can we match word[idx..] starting at cell (r, c)?
    bool dfs(vector<vector<char>>& board, const string& word, int r, int c, int idx) {
        if (idx == (int)word.size()) return true;                 // all letters matched
        if (r < 0 || r >= rows || c < 0 || c >= cols) return false;
        if (board[r][c] != word[idx]) return false;               // wrong letter or already used

        char saved = board[r][c];
        board[r][c] = '#';                                        // mark as used

        bool found = dfs(board, word, r + 1, c, idx + 1) ||       // down
                     dfs(board, word, r - 1, c, idx + 1) ||       // up
                     dfs(board, word, r, c + 1, idx + 1) ||       // right
                     dfs(board, word, r, c - 1, idx + 1);         // left

        board[r][c] = saved;                                      // unmark (backtrack)
        return found;
    }

public:
    bool exist(vector<vector<char>>& board, const string& word) {
        rows = board.size();
        cols = rows ? board[0].size() : 0;
        if (word.empty()) return true;
        if ((long long)word.size() > (long long)rows * cols) return false;

        // Quick reject: board must contain enough of every letter in the word
        unordered_map<char, int> have;
        for (auto& row : board) for (char ch : row) have[ch]++;
        for (char ch : word) if (--have[ch] < 0) return false;

        for (int r = 0; r < rows; ++r)
            for (int c = 0; c < cols; ++c)
                if (dfs(board, word, r, c, 0)) return true;
        return false;
    }
};

int main() {
    vector<vector<char>> board = {
        {'A', 'B', 'C', 'E'},
        {'S', 'F', 'C', 'S'},
        {'A', 'D', 'E', 'E'}
    };

    Solution sol;
    for (string word : {"ABCCED", "SEE", "ABCB"}) {
        cout << word << " -> " << (sol.exist(board, word) ? "true" : "false") << "\n";
    }

    // Custom input: m n, then m rows of n characters, then the word
    int m, n;
    cout << "\nEnter m n, the grid, and the word: ";
    if (cin >> m >> n && m > 0 && n > 0) {
        vector<vector<char>> grid(m, vector<char>(n));
        for (auto& row : grid)
            for (char& ch : row) cin >> ch;
        string word;
        cin >> word;
        cout << (sol.exist(grid, word) ? "true" : "false") << "\n";
    }
    return 0;
}