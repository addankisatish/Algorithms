#include <iostream>
using namespace std;

bool isVowel(char c) {
    return c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u';
}

int maxVowelsBySlidingWindow(string s, int k) {
    int n = s.size();

    // 1. Build the first window
    int windowCount = 0;
    for (int i = 0; i < k; ++i) {
        windowCount += isVowel(s[i]);
    }
    int maxCount = windowCount;

    // 2. Slide the window one step at a time
    for (int j = k; j < n; ++j) {
        windowCount += isVowel(s[j]);       // add the new right char
        windowCount -= isVowel(s[j - k]);   // remove the old left char
        maxCount = max(maxCount, windowCount);
    }
    return maxCount;
}

int maxConsonentsBySlidingWindow(string s, int k) {
    int n = s.size();

    // 1. Build the first window
    int windowCount = 0;
    for (int i = 0; i < k; ++i) {
        windowCount += !isVowel(s[i]);
    }
    int maxCount = windowCount;

    // 2. Slide the window one step at a time
    for (int j = k; j < n; ++j) {
        windowCount += !isVowel(s[j]);       // add the new right char
        windowCount -= !isVowel(s[j - k]);   // remove the old left char
        maxCount = max(maxCount, windowCount);
    }
    return maxCount;
}




int main() {
    cout << maxVowelsBySlidingWindow("abciiidef", 3) << "\n";  // expected 3
    cout << maxVowelsBySlidingWindow("aeiou", 2) << "\n";      // expected 2
    cout << maxVowelsBySlidingWindow("leetcode", 3) << "\n";   // expected 2
    cout << maxVowelsBySlidingWindow("rhythms", 4) << "\n";    // expected 0
    return 0;
}