// Minimum Window Substring
// Problem: Given two strings s and t of lengths m and n respectively,
// return the minimum window substring of s such that every character
// in t (including duplicates) is included in the window. If there is
// no such substring, return the empty string "".
//
// Approach: Sliding window.
// 1. Build a frequency map `need` of characters required from t.
// 2. Expand the window by moving `right`, adding characters and
//    tracking how many of the *required* characters are currently
//    satisfied (`formed` counts distinct chars in `need` whose
//    current window count has reached the required count).
// 3. Once all required characters are satisfied (formed == required),
//    try to shrink the window from `left` as much as possible while
//    it remains valid, recording the smallest valid window seen.
// 4. Continue until `right` reaches the end of s.
//
// Time Complexity: O(|s| + |t|) — each character of s is visited at
// most twice (once by right, once by left).
// Space Complexity: O(|s| + |t|) for the frequency maps (bounded by
// the character set size, so effectively O(1) for fixed alphabets).

#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include <climits>
using namespace std;

string minWindow(const string& s, const string& t) {
    if (s.empty() || t.empty() || t.size() > s.size()) return "";

    unordered_map<char, int> need;
    for (char c : t) need[c]++;

    int required = (int)need.size();  // number of distinct chars needed
    int formed = 0;                   // number of distinct chars currently satisfied

    unordered_map<char, int> windowCounts;

    int left = 0;
    int bestLen = INT_MAX;
    int bestStart = 0;

    for (int right = 0; right < (int)s.size(); ++right) {
        char c = s[right];
        windowCounts[c]++;

        auto it = need.find(c);
        if (it != need.end() && windowCounts[c] == it->second) {
            formed++;
        }

        // Try to shrink the window from the left while it's still valid
        while (left <= right && formed == required) {
            if (right - left + 1 < bestLen) {
                bestLen = right - left + 1;
                bestStart = left;
            }

            char leftChar = s[left];
            windowCounts[leftChar]--;
            auto leftIt = need.find(leftChar);
            if (leftIt != need.end() && windowCounts[leftChar] < leftIt->second) {
                formed--;
            }
            left++;
        }
    }

    return bestLen == INT_MAX ? "" : s.substr(bestStart, bestLen);
}

int main() {
    struct TestCase {
        string s;
        string t;
        string expected;
    };

    vector<TestCase> tests = {
        {"ADOBECODEBANC", "ABC", "BANC"},
        {"a", "a", "a"},
        {"a", "aa", ""},
        {"", "A", ""},
        {"A", "", ""},
        {"aa", "aa", "aa"},
        {"ab", "b", "b"},
        {"cabwefgewcwaefgcf", "cae", "cwae"},
        {"aabbbc", "abbc", "abbbc"}      // t has duplicate 'b' -> window needs >=2 b's
    };

    for (const auto& tc : tests) {
        string result = minWindow(tc.s, tc.t);
        cout << "s = \"" << tc.s << "\", t = \"" << tc.t << "\""
             << " -> result = \"" << result << "\""
             << " (expected \"" << tc.expected << "\") "
             << (result == tc.expected ? "PASS" : "FAIL")
             << endl;
    }

    return 0;
}