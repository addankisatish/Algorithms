// A string is "happy" if it has no three consecutive identical characters.
// Given counts a, b, c (max allowed uses of 'a', 'b', 'c' respectively),
// build the LONGEST possible happy string using at most that many of each.
//
// Approach: greedy + max-heap. At each step, try to use the character with
// the most remaining count. If using it would create three-in-a-row,
// use the SECOND most frequent instead.

#include <iostream>
#include <queue>
#include <string>
#include <tuple>

using namespace std;

// Custom comparator for max-heap (priority queue)
struct Compare {
    bool operator() (pair<int, char> a, pair<int, char> b) {
        return a.first < b.first;
    }
};

string longestDiverseString(int a, int b, int c) {

    // max-heap
    priority_queue<pair<int, char>, vector<pair<int, char>>, Compare> pq;

    // Push counts of 'a', 'b', 'c' into the max heap if they are greater than 0
    if (a > 0) pq.push(make_pair(a, 'a'));
    if (b > 0) pq.push(make_pair(b, 'b'));
    if (c > 0) pq.push(make_pair(c, 'c'));

    string result = "";

    // Process the heap until empty or no valid characters can be added
    while (!pq.empty()) {
        pair<int, char> topElement = pq.top();
        pq.pop();
        int count = topElement.first;
        char character = topElement.second;

        // Check if the last two characters in result are the same
        if (result.size() >= 2 && result.back() == character && result[result.size() - 2] == character) {
            // If rule is violated and no alternative character exists, break the loop
            if (pq.empty()) break;

            // Use the next most frequent character
            pair<int, char> secondElement = pq.top();
            pq.pop();
            result += secondElement.second;

            // Push the alternative character back with updated count
            if (--secondElement.first > 0) pq.push(secondElement);

            // Push the original character back for later use
            pq.push(topElement);
        } 
        else {
            // If no violation, add the current character to result
            result += character;
            if (--count > 0) pq.push(make_pair(count, character));
        }
    }

    return result;
}

// Driver code
int main() {
    vector<tuple<int, int, int>> test_cases = {
        {1, 1, 7},  
        {2, 2, 1},  
        {7, 2, 0},  
        {0, 0, 0},  
        {10, 5, 3}, 
        {3, 3, 3},  
    };

    int test_case_num = 1;
    for (const auto& test_case : test_cases) {
        int a, b, c;
        tie(a, b, c) = test_case;

        cout << test_case_num++ << ".\t a: " << a << ", b: " << b << ", c: " << c << endl;
        string result = longestDiverseString(a, b, c);
        cout << "\n\t Longest Happy String: " << result << endl;
        cout << string(100, '-') << endl;
    }

    return 0;
}