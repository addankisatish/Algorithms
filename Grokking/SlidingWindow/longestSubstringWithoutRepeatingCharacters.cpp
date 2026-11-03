#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>
using namespace std;

int lengthOfLongestSubstring(string str) {
    unordered_map<char, int> lastIndex; // char -> last seen index
    int maxLen = 0;
    int start = 0; // left boundary of current window

    for(int end = 0; end < str.length(); ++end) {
        // Get the char at the index
        char c = str[end];

        // check if the character is repeating and within the current window,
        // move the start point after the last occurance
        if((lastIndex.find(c) != lastIndex.end()) && (lastIndex[c] >= start)) {
            start = lastIndex[c] + 1;
        }
        
        // Update the index of this character in the map
        lastIndex[c] = end;

        maxLen = max(maxLen, end-start+1);
    }
    return maxLen;
}

int main()
{
    std::vector<std::string> str = {"abcabcbb",
        "pwwkew",
        "bbbbb",
        "ababababa",
        "",
        "ABCDEFGHI",
        "ABCDEDCBA",
        "AAAABBBBCCCCDDDD"};
    for (int i = 0; i < str.size(); i++)
    {
        std::cout << (i + 1) << ". \tInput string: " << str[i] << std::endl;
        std::cout << "\tLength of longest substring: " << lengthOfLongestSubstring(str[i]) << std::endl;
        std::cout << std::string(100, '-') << std::endl;
    }
}