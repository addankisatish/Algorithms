/******************

Problem: answerKey is a string of 'T' and 'F'. 
You may change at most k answers (T to F or F to T). 
Return the length of the longest run of identical answers you can get.

Idea: This is LC 1004 (Max Consecutive Ones III) twice. 
A window can become all T if it has at most k Fs, and all F if it has at most k Ts. 
Run the shrink loop once for each target letter and take the larger result.
 
******************/

#include <iostream>
#include <vector>
using namespace std;

int longestWithTarget(const string& s, int k, char target) {
    int n = s.size();
    int l = 0, bad = 0, best = 0;

    for (int r = 0; r < n; ++r) {
        if (s[r] != target) bad++;               // 1. add the right char

        while (bad > k) {                        // 2. too many flips needed: shrink
            if (s[l] != target) bad--;
            l++;
        }

        best = max(best, r - l + 1);             // 3. window is valid, record
    }
    return best;
}

int maxConsecutiveAnswersBySlidingWindow(string answerKey, int k) {
    return max(longestWithTarget(answerKey, k, 'T'),
               longestWithTarget(answerKey, k, 'F'));
}

int main() {
    cout << maxConsecutiveAnswersBySlidingWindow("TTFF", 2) << "\n";        // expected 4
    cout << maxConsecutiveAnswersBySlidingWindow("TFFT", 1) << "\n";        // expected 3
    cout << maxConsecutiveAnswersBySlidingWindow("TTFTTFTT", 1) << "\n";    // expected 5
    cout << maxConsecutiveAnswersBySlidingWindow("T", 0) << "\n";           // expected 1
    return 0;
}