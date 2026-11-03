/**********************

Problem: Given strings s and t, return the shortest substring of s that contains every character of t (including duplicates).
Return "" if none exists.

Idea: This is Pattern C: expand r until the window covers t, then shrink from the left while it still covers t, 
recording the best window each time. 
The validity check uses the missing counter from Find All Anagrams, so it stays O(1) per step.

State: need[128] (how many of each char the window still needs) plus missing (total needed chars not yet covered)
add c: if need[c] > 0 before the decrement, that copy was useful, so missing--. Then need[c]--.
valid when: missing == 0
remove c: need[c]++. If need[c] > 0 afterward, a useful copy left, so missing++.
update (inside loop): if shorter, record bestLen and bestStart

need[c] goes negative when the window holds surplus copies of c, 
which is exactly what lets the left side shrink past extras.
 
***********************/

#include <iostream>
#include <vector>
using namespace std;

string minWindowBySlidingWindow(string s, string t) {
    int n = s.size();
    if (t.size() > s.size()) return "";

    vector<int> need(128, 0);
    for (char c : t) need[c]++;
    int missing = t.size();                      // chars still needed to cover t

    int l = 0, bestLen = INT_MAX, bestStart = 0;

    for (int r = 0; r < n; ++r) {
        if (need[s[r]] > 0) missing--;           // 1. add the right char
        need[s[r]]--;

        while (missing == 0) {                   // 2. valid: try to shrink
            if (r - l + 1 < bestLen) {           // 3. record inside the loop
                bestLen = r - l + 1;
                bestStart = l;
            }
            need[s[l]]++;                        // remove the left char
            if (need[s[l]] > 0) missing++;       // a useful char just left
            l++;
        }
    }
    return bestLen == INT_MAX ? "" : s.substr(bestStart, bestLen);
}

int main() {
    cout << "[" << minWindowBySlidingWindow("ADOBECODEBANC", "ABC") << "]\n";  // expected [BANC]
    cout << "[" << minWindowBySlidingWindow("a", "a") << "]\n";                // expected [a]
    cout << "[" << minWindowBySlidingWindow("a", "aa") << "]\n";               // expected []
    cout << "[" << minWindowBySlidingWindow("aa", "aa") << "]\n";              // expected [aa]
    cout << "[" << minWindowBySlidingWindow("ab", "b") << "]\n";               // expected [b]
    return 0;
}