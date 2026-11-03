// Longest Repeating Character Replacement
// Problem: Given a string s and an integer k, you can choose any character
// of the string and change it to any other uppercase English character,
// at most k times. Return the length of the longest substring containing
// the same letter you can get after performing the above operations.
//
// Approach: Sliding window.
// Keep a window [left, right] and a frequency count of characters inside it.
// At any point, the window is valid if:
//     (window length) - (count of the most frequent character in window) <= k
// i.e., the number of characters that would need to be replaced is <= k.
// If the window becomes invalid, shrink it from the left.
// The answer is the maximum window length ever observed.
//
// Time Complexity: O(n), where n = s.size() (each character is visited
// at most twice: once by 'right', once by 'left').
// Space Complexity: O(1) (fixed-size array of 26 for uppercase letters).

#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
using namespace std;

int characterReplacement(const string& s, int k) {
    vector<int> count(26, 0);
    int left = 0;
    int maxCount = 0;   // count of the most frequent character in current window
    int maxLength = 0;

    for (int right = 0; right < (int)s.size(); ++right) {
        count[s[right] - 'A']++;
        maxCount = max(maxCount, count[s[right] - 'A']);

        // If the number of characters to replace exceeds k, shrink window
        while ((right - left + 1) - maxCount > k) {
            count[s[left] - 'A']--;
            left++;
            // Note: maxCount is NOT recalculated here on purpose.
            // It may become stale (too high), but that's fine because
            // the window size only needs to be non-decreasing for the
            // final answer to be correct — a stale maxCount can only
            // cause the window to shrink less aggressively, never grow
            // incorrectly, so maxLength remains correct.
        }

        maxLength = max(maxLength, right - left + 1);
    }

    return maxLength;
}

int main() {
    struct TestCase {
        string s;
        int k;
        int expected;
    };

    vector<TestCase> tests = {
        {"ABAB", 2, 4},
        {"AABABBA", 1, 4},
        {"AAAA", 2, 4},
        {"ABCDE", 1, 2},
        {"A", 0, 1},
        {"", 2, 0},
        {"ABBB", 2, 4}
    };

    for (const auto& t : tests) {
        int result = characterReplacement(t.s, t.k);
        cout << "s = \"" << t.s << "\", k = " << t.k
             << " -> result = " << result
             << " (expected " << t.expected << ") "
             << (result == t.expected ? "PASS" : "FAIL")
             << endl;
    }

    return 0;
}