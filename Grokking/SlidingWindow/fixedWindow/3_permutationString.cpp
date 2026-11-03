/*************

Problem: Given strings s1 and s2, return true if s2 contains a permutation of s1 as a substring.

Idea: A permutation of s1 has exactly the same character counts as s1. 
So slide a window of length k = s1.size() over s2 and check whether the window's frequency table equals s1's.

State: a 26-length frequency array for the window
add: windowFreq[s2[j] - 'a']++
remove: windowFreq[s2[j - k] - 'a']--
update: if windowFreq == need, return true
  
**********************/

#include <iostream>
#include <vector>
using namespace std;

bool checkInclusionBySlidingWindow(string s1, string s2) {
    int k = s1.size();
    int n = s2.size();
    if (k > n) return false;                 // window can never fit

    vector<int> need(26, 0), windowFreq(26, 0);
    for (char c : s1) need[c - 'a']++;       // target frequencies

    // 1. Build the first window
    for (int i = 0; i < k; ++i) {
        windowFreq[s2[i] - 'a']++;
    }
    if (windowFreq == need) return true;

    // 2. Slide the window one step at a time
    for (int j = k; j < n; ++j) {
        windowFreq[s2[j] - 'a']++;           // add the new right char
        windowFreq[s2[j - k] - 'a']--;       // remove the old left char
        if (windowFreq == need) return true;
    }
    return false;
}

int findPermutationStart(string s1, string s2) {
    int k = s1.size();
    int n = s2.size();
    if (k > n) return -1;                 // window can never fit

    vector<int> need(26, 0), windowFreq(26, 0);
    for (char c : s1) need[c - 'a']++;       // target frequencies

    // 1. Build the first window
    for (int i = 0; i < k; ++i) {
        windowFreq[s2[i] - 'a']++;
    }
    if (windowFreq == need) return 0;

    // 2. Slide the window one step at a time
    for (int j = k; j < n; ++j) {
        windowFreq[s2[j] - 'a']++;           // add the new right char
        windowFreq[s2[j - k] - 'a']--;       // remove the old left char
        if (windowFreq == need) return j-k+1;
    }
    return -1;
}

int main() {
    cout << boolalpha;
    cout << checkInclusionBySlidingWindow("ab", "eidbaooo") << "\n";   // expected true  ("ba")
    cout << checkInclusionBySlidingWindow("ab", "eidboaoo") << "\n";   // expected false
    cout << checkInclusionBySlidingWindow("abc", "ab") << "\n";        // expected false (s1 longer)
    cout << checkInclusionBySlidingWindow("adc", "dcda") << "\n";      // expected true  ("cda")
    return 0;
}