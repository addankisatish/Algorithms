// for each index i, find the length of the shortest subarray starting at i that contains at least K distinct talents, 
// or -1 if none exists.

// Example: talent = {1, 2, 1, 3, 2, 3}, K = 3 → output 4 3 2 -1 -1 -1
// (from index 0 you need 1 2 1 3; from index 1, 2 1 3; from index 2, 1 3 2... wait, that’s 3, so let me be careful below.)

// Correct output for that example: 4 3 3 -1 -1 -1. From index 2, {1, 3, 2} takes 3 cards. From index 3 onward, 
// only talents 3 and 2 remain, so it’s impossible.

#include <iostream>
#include <vector>
#include <unordered_set>
#include <unordered_map>
using namespace std;

vector<int> bruteForce(const vector<int>& talent, int k) {
    int n = talent.size();
    vector<int> ans(n, -1);

    for (int i = 0; i < n; ++i) {
        unordered_set<int> seen;
        for (int j = i; j < n; ++j) {
            seen.insert(talent[j]);
            if ((int)seen.size() >= k) {
                ans[i] = j - i + 1;
                break;
            }
        }
    }
    return ans;
}

vector<int> optimized(const vector<int>& talent, int k) {
    int n = talent.size();
    vector<int> ans(n, -1);
    unordered_map<int, int> freq;
    int distinct = 0;
    int r = 0;  // window is [i, r)

    for (int i = 0; i < n; ++i) {
        // Grow until the window has k distinct talents or we hit the end.
        while (r < n && distinct < k) {
            if (freq[talent[r]]++ == 0) ++distinct;
            ++r;
        }
        if (distinct >= k) ans[i] = r - i;
        else break;  // no later start can succeed either; rest stay -1

        // Remove talent[i] before moving the left side forward.
        if (--freq[talent[i]] == 0) --distinct;
    }
    return ans;
}

int main() {
    vector<int> talent = {1, 2, 1, 3, 2, 3};
    vector<int> a = bruteForce(talent, 3);  // include bruteForce above
    vector<int> b = optimized(talent, 3);
    for(int x : a) {
        cout << x << " ";
    }
    cout << endl;
    for (int x : b) cout << x << ' ';
    cout << '\n';
    cout << (a == b ? "match" : "MISMATCH") << '\n';
}