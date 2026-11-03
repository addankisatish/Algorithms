#include <iostream>
#include <vector>
using namespace std;

int compress(vector<char>& chars) {
        int n = chars.size();
        int write = 0;   // position to write compressed output
        int read = 0;    // start of current group

        while (read < n) {
            char c = chars[read];
            int start = read;
            while (read < n && chars[read] == c) {
                read++;
            }
            int groupLen = read - start;

            // write the character
            chars[write++] = c;

            // write the length (if more than 1) as individual digit chars
            if (groupLen > 1) {
                string lenStr = to_string(groupLen);
                for (char digit : lenStr) {
                    chars[write++] = digit;
                }
            }
        }

        return write;
    }