/* ************************** 
  Statement:

  Write a function that takes a string as input and checks whether it can be a 
  valid palindrome by removing at most one character from it.

  Solution:

  The algorithm uses a two pointer technique to determine whether a string is a palindrome 
  or can be transformed into it by removing at most one character, 
  where one pointer starts at the beginning and the other at the end. 
  As the pointers move toward each other, they compare the corresponding characters. 
  If all pairs match, the string is a palindrome. 
  However, if a mismatch is detected, the algorithm explores two possibilities: 
  removing the character at either pointer and checking if the resulting substring forms a palindrome. 
  If either check passes, the function returns TRUE; otherwise, it returns FALSE.
**************************************/

#include <iostream>
#include <string>

bool IsSubstringPalindrome(const std::string& str, int left, int right) {
    while (left < right) {
        // If the characters at left and right indexes are not equal, the substring is not a palindrome
        if (str[left] != str[right]) {
            return false;
        }
        // Move the left index forward and the right index backward
        ++left;
        --right;
    }
    // If the substring is a palindrome, return true
    return true;
}

bool IsPalindrome(const std::string& str) {
    int leftIndex = 0;
    int rightIndex = str.length() - 1;
    
    while (leftIndex < rightIndex) {
        // If the characters at start and end indexes are not equal, 
        // the string is not a palindrome
        if (str[leftIndex] != str[rightIndex]) {
            // Check if string s excluding character at start index or end index is a
            // palindrome by calling IsSubstringPalindrome function
            return (IsSubstringPalindrome(str, leftIndex + 1, rightIndex) ||
                    IsSubstringPalindrome(str, leftIndex, rightIndex - 1));
        }
        // Move the start index forward and the end index backward
        ++leftIndex;
        --rightIndex;
    }
    // If the string is a palindrome, return true
    return true;
}

// Driver code
int main() {
    std::string inputs[] = {"madame", "dead", "abca", "tebbem", "eeccccbebaeeabebccceea"};
    for (int i = 0; i < sizeof(inputs) / sizeof(inputs[0]); ++i) {
        std::cout << i + 1 << ".\tString: " << inputs[i] << std::endl;
        std::cout << "\n\tValid Palindrome: " << (IsPalindrome(inputs[i]) ? "true" : "false") << std::endl;
        std::cout << std::string(100, '-') << std::endl;
    }
    return 0;
}
