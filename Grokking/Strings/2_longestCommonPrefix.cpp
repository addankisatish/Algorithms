// Write a function to find the longest common prefix string amongst an array of strings.
// If there is no common prefix, return an empty string "".

#include <iostream>
#include <vector>
#include <string>
using namespace std;

class Solution {
public:
    // Complexity: O(S) time in the worst case, where S is the total number of characters across all strings. 
    // Extra space is O(1) apart from the returned string.
    
    string longestCommonPrefix(vector<string>& strs) {
        if (strs.empty()) return "";

        // Check each character position of the first string
        for (int i = 0; i < (int)strs[0].size(); i++) {
            char c = strs[0][i];
            for (int j = 1; j < (int)strs.size(); j++) {
                // Stop if this string is too short or has a different character
                if (i >= (int)strs[j].size() || strs[j][i] != c)
                    return strs[0].substr(0, i);
            }
        }
        return strs[0];   // the whole first string is the common prefix
    }
};

int main() {
    Solution s;
    vector<vector<string>> tests = {
        {"flower", "flow", "flight"},        // -> "fl"
        {"dog", "racecar", "car"},           // -> ""
        {"interview", "internet", "inter"},  // -> "inter"
        {"alone"},                           // -> "alone"
        {"", "abc"},                         // -> ""
        {"same", "same", "same"}             // -> "same"
    };
    for (auto& t : tests)
        cout << "\"" << s.longestCommonPrefix(t) << "\"\n";
    return 0;
}

