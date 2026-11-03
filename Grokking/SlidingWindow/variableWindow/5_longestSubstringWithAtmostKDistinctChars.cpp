/**************************

Problem: Given a string s and an integer k, 
return the length of the longest substring that contains at most k distinct characters.

Idea: Track how many times each character appears in the window and how many different characters are present. 
If the distinct count goes above k, shrink from the left until it drops back to k.

State: cnt[256] plus distinct (number of characters with count > 0)
add: if (cnt[s[r]]++ == 0) distinct++ (a brand-new character entered)
invalid when: distinct > k
remove: if (--cnt[s[l]] == 0) distinct--, then l++ (a character fully left)
update: best = max(best, r - l + 1)
  
*/

#include <iostream>
#include <vector>
using namespace std;

int lengthOfLongestSubstringKDistinct(string s, int k) {
    int n = s.size();
    if (k == 0) return 0;
    vector<int> cnt(256, 0);
    int l = 0, distinct = 0, best = 0;

    for (int r = 0; r < n; ++r) {
        if (cnt[(unsigned char)s[r]]++ == 0) distinct++;     // 1. add the right char

        while (distinct > k) {                               // 2. too many types: shrink
            if (--cnt[(unsigned char)s[l]] == 0) distinct--;
            l++;
        }

        best = max(best, r - l + 1);                         // 3. window is valid, record
    }
    return best;
}

int main() {
    cout << lengthOfLongestSubstringKDistinct("eceba", 2) << "\n";       // expected 3 ("ece")
    cout << lengthOfLongestSubstringKDistinct("aa", 1) << "\n";          // expected 2
    cout << lengthOfLongestSubstringKDistinct("abcadcacacaca", 3) << "\n"; // expected 11
    cout << lengthOfLongestSubstringKDistinct("abc", 0) << "\n";         // expected 0
    cout << lengthOfLongestSubstringKDistinct("", 2) << "\n";            // expected 0
    return 0;
}