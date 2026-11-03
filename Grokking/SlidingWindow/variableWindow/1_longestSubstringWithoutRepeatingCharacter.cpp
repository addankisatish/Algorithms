// Problem: Given a string s, return the length of the longest substring that contains no repeated characters.

// Idea: Expand r one character at a time. 
// If the new character creates a duplicate, move l forward (removing characters) until the duplicate is gone.
// The window s[l..r] is then always duplicate-free, so its length is a candidate answer.

#include <iostream>
#include <vector>
using namespace std;

int lengthOfLongestSubstringBySlidingWindow(string s) {
    int n = s.size();
    vector<int> cnt(256, 0);
    int l = 0, best = 0;

    for (int r = 0; r < n; ++r) {
        cnt[(unsigned char)s[r]]++;                    // 1. add the right char

        while (cnt[(unsigned char)s[r]] > 1) {         // 2. duplicate found: shrink
            cnt[(unsigned char)s[l]]--;
            l++;
        }

        best = max(best, r - l + 1);                   // 3. window is valid, record
    }
    return best;
}

int main() {
    cout << lengthOfLongestSubstringBySlidingWindow("abcabcbb") << "\n";  // expected 3 ("abc")
    cout << lengthOfLongestSubstringBySlidingWindow("bbbbb") << "\n";     // expected 1 ("b")
    cout << lengthOfLongestSubstringBySlidingWindow("pwwkew") << "\n";    // expected 3 ("wke")
    cout << lengthOfLongestSubstringBySlidingWindow("") << "\n";          // expected 0
    cout << lengthOfLongestSubstringBySlidingWindow("dvdf") << "\n";      // expected 3 ("vdf")
    return 0;
}