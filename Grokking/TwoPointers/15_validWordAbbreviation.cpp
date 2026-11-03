/***********
 * Statement
 * A string can be abbreviated by replacing any number of non-adjacent, 
 * non-empty substrings with their respective lengths. 
 * The numeric replacements must not contain leading zeros.

 * Given a string word and an abbreviation abbr, determine whether abbr is a valid abbreviation of word.
 * The abbreviation abbr consists of lowercase English letters and numeric values. 
 * Each numeric value in abbr represents the number of characters skipped in word. 
 * Letters in abbr must match the corresponding characters in word exactly. 
 * The abbreviation is valid if and only if it fully accounts for every character in word 
 * from left to right with no characters remaining or missing.
 * *******************************/

#include <iostream>
#include <string>
#include <vector>
#include <tuple>
using namespace std;

// Determine whether abbr is a valid abbreviation of word
bool ValidWordAbbreviation(const string& word, const string& abbr) {
    // Initialize two pointers for word and abbr
    int i = 0; // pointer for word
    int j = 0; // pointer for abbr

    // Traverse both strings simultaneously
    while (i < (int)word.size() && j < (int)abbr.size()) {
        // If current abbr char is a digit
        if (isdigit(abbr[j])) {
            // Leading zeros are not allowed
            if (abbr[j] == '0') {
                return false;
            }
            // Build the full number from consecutive digits
            int num = 0;
            while (j < (int)abbr.size() && isdigit(abbr[j])) {
                num = num * 10 + (abbr[j] - '0');
                j++;
            }
            // Skip that many characters in word
            i += num;
        } else {
            // Characters must match exactly
            if (word[i] != abbr[j]) {
                return false;
            }
            // Move both pointers forward
            i++;
            j++;
        }
    }

    // Both pointers must reach the end for a valid abbreviation
    return i == (int)word.size() && j == (int)abbr.size();
}

int main() {
    vector<tuple<string, string, bool>> testCases = {
        {"substitution", "s10n", true},
        {"word", "4", true},
        {"hello", "h3o", true},
        {"abbreviation", "a]2r0eviati2", false},
        {"abcdefg", "a05g", false},
    };

    // Iterate through each test case and print results
    int idx = 1;
    for (auto& [word, abbr, expected] : testCases) {
        bool result = ValidWordAbbreviation(word, abbr);
        cout << idx << ".\tword: [\"" << word << "\"]" << endl;
        cout << "\tabbr: \"" << abbr << "\"" << endl;
        cout << "\tResult: " << (result ? "true" : "false") << endl;
        cout << string(100, '-') << endl;
        idx++;
    }

    return 0;
}
