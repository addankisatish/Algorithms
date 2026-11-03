/**************************

Problem: Given a string s of uppercase English letters and an integer k, 
you may replace at most k characters with any other uppercase letter. 
Return the length of the longest substring that can be made all one letter.

Idea: In any window, the best strategy is to keep the most frequent letter and replace everything else. 
So the number of replacements needed is:

replacements = windowLength − (count of the most frequent letter in the window)

The window is valid if replacements <= k, and invalid if replacements > k.

State: cnt[26] plus maxFreq (highest count of any letter in the window)
add: cnt[s[r] - 'A']++, then maxFreq = max(maxFreq, cnt[s[r] - 'A'])
invalid when: (r - l + 1) - maxFreq > k
remove: cnt[s[l] - 'A']--, then l++
update: best = max(best, r - l + 1)
 
*************************/

#include <iostream>
#include <vector>
using namespace std;

int characterReplacementBySlidingWindow(string s, int k) {
    int n = s.size();
    vector<int> cnt(26, 0);
    int l = 0, maxFreq = 0, best = 0;

    for (int r = 0; r < n; ++r) {
        cnt[s[r] - 'A']++;                              // 1. add the right char
        maxFreq = max(maxFreq, cnt[s[r] - 'A']);

        while ((r - l + 1) - maxFreq > k) {             // 2. too many replacements: shrink
            cnt[s[l] - 'A']--;
            l++;
        }

        best = max(best, r - l + 1);                    // 3. window is valid, record
    }
    return best;
}

int characterReplacement(string s, int k) {
    int freq[26] = {};
    int left = 0, maxLen = 0;

    for (int right = 0; right < s.size(); right++) {
        freq[s[right] - 'A']++;

        // Shrink window until it's valid
        while ((right - left + 1) - *max_element(freq, freq + 26) > k) {
            freq[s[left] - 'A']--;
            left++;
        }
        maxLen = max(maxLen, right - left + 1);
    }
    return maxLen;
}

int main() {
    cout << characterReplacementBySlidingWindow("ABAB", 2) << "\n";      // expected 4
    cout << characterReplacementBySlidingWindow("AABABBA", 1) << "\n";   // expected 4
    cout << characterReplacementBySlidingWindow("AAAA", 0) << "\n";      // expected 4
    cout << characterReplacementBySlidingWindow("ABCD", 0) << "\n";      // expected 1
    return 0;
}