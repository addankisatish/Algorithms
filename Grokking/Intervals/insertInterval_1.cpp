#include <iostream>
#include <vector>
using namespace std;

vector<vector<int>> insertInterval(vector<vector<int>> existingIntervals, vector<int> newInterval)
{
    vector<vector<int>> result;
    int n = existingIntervals.size();
    int i = 0;
    
    while((i < n) && (existingIntervals[i][1] < newInterval[0])) {
        result.push_back(existingIntervals[i]);
        i++;
    }
    
    while((i < n) && (existingIntervals[i][0] <= newInterval[1])) {
        newInterval[0] = min(newInterval[0], existingIntervals[i][0]);
        newInterval[1] = max(newInterval[1], existingIntervals[i][1]);
        i++;
    }
    result.push_back(newInterval);
    
    while(i < n) {
        result.push_back(existingIntervals[i]);
        i++;
    }
    return result;
}
