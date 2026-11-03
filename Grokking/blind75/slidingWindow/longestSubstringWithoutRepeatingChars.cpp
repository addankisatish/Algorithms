#include <iostream>
#include <string>
#include <unordered_map>
using namespace std;

int lengthOfLongestSubstring(string s) {
    // Defines a map where the char is last seen
    unordered_map<char, int> lastSeenAt;
    int longest = 0;
    int start = 0;

    for(int end = 0; end < s.length(); ++end) {
        char c = s[end];
        
        // Check if we have already seen this character
        if((lastSeenAt.find(c) != lastSeenAt.end()) && (lastSeenAt[c] >= start)) {
            start = lastSeenAt[c] + 1;
        }

        lastSeenAt[c] = end;
        longest = max(longest, end-start+1);
    }
    return longest;
}

int main() {
    string str = "zxyzxyz";
    cout << lengthOfLongestSubstring(str) << endl;

    string str2 = "xxxx";
    cout << lengthOfLongestSubstring(str2) << endl;
    return 0;
}