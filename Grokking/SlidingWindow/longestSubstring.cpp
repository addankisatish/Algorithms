#include <iostream>
#include <string>
#include <unordered_map>
using namespace std;

string longestSubstring(string s) {
    unordered_map<char, int> lastIndex; // char -> last seen index
    int maxLen = 0;
    int start = 0;       // left boundary of current window
    int bestStart = 0;   // start index of the best substring found

    for (int end = 0; end < s.length(); end++) {
        char c = s[end];

        // If character was seen before and is within current window,
        // move start to right after its last occurrence
        if (lastIndex.find(c) != lastIndex.end() && lastIndex[c] >= start) {
            start = lastIndex[c] + 1;
        }

        lastIndex[c] = end; // update last seen index

        int currentLen = end - start + 1;
        if (currentLen > maxLen) {
            maxLen = currentLen;
            bestStart = start;
        }
    }

    return s.substr(bestStart, maxLen);
}

int main() {
    string s;
    cout << "Enter a string: ";
    getline(cin, s);

    string result = longestSubstring(s);
    cout << "Longest substring without repeating characters: \"" << result << "\"" << endl;
    cout << "Length: " << result.length() << endl;

    return 0;
}