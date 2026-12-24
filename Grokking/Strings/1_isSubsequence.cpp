// Given two strings s and t, return true if s is a subsequence of t, or false otherwise.

// A subsequence of a string is a new string that is formed from the original string by deleting some (can be none) 
// of the characters without disturbing the relative order of the remaining characters. 

// For example, "ace" is a subsequence of "abcde" while "aec" is not.

class Solution {
public:
    bool isSubsequence(string s, string t) {
        int sLen = s.size();
        int tLen = t.size();

        if(sLen > tLen) return false;

        int matched = 0;
        int sIndex = 0;
        for(int i = 0; i < tLen; i++) {
            // both chars matched
            if(t[i] == s[sIndex]) {
                sIndex++;
                matched++;
            }
        }
        if(matched == sLen) return true;
        return false; 

    }
};