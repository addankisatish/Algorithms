// You are given an array of CPU tasks represented by uppercase letters (A to Z) and an integer n, 
// which denotes the cooling period required between any two identical tasks. 
// Each task takes exactly one CPU interval to execute. Therefore, each CPU interval can 
// either perform a task or remain idle. Tasks can be executed in any order, but the same task 
// must be separated by at least n intervals.

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int leastInterval(vector<char>& tasks, int n) {
    vector<int> freq(26, 0);
    for (char task : tasks) {
        freq[task - 'A']++;
    }

    int maxFreq = *max_element(freq.begin(), freq.end());

    int maxCount = 0;
    for (int f : freq) {
        if (f == maxFreq) maxCount++;
    }

    int intervalsFromFormula = (maxFreq - 1) * (n + 1) + maxCount;

    return max((int)tasks.size(), intervalsFromFormula);
}

int main() {
    vector<char> tasks = {'A','A','A','B','B','B'};
    int n = 2;

    cout << "Minimum intervals: " << leastInterval(tasks, n) << endl;

    return 0;
}