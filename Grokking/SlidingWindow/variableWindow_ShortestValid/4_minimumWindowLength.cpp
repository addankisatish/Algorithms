#include <iostream>
#include <vector>
using namespace std;

int minWindowLength(string s, string t) {
    int n = s.size();
    if (t.size() > s.size()) return 0;

    vector<int> need(128, 0);
    for (char c : t) need[c]++;
    int missing = t.size();

    int l = 0, bestLen = INT_MAX;

    for (int r = 0; r < n; ++r) {
        if (need[s[r]] > 0) missing--;
        need[s[r]]--;

        while (missing == 0) {
            bestLen = min(bestLen, r - l + 1);
            need[s[l]]++;
            if (need[s[l]] > 0) missing++;
            l++;
        }
    }
    return bestLen == INT_MAX ? 0 : bestLen;
}

int main() {
    cout << minWindowLength("ADOBECODEBANC", "ABC") << "\n";  // expected 4
    cout << minWindowLength("a", "a") << "\n";                // expected 1
    cout << minWindowLength("a", "aa") << "\n";               // expected 0
    cout << minWindowLength("aa", "aa") << "\n";              // expected 2
    return 0;
}