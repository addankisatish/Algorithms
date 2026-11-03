// You are given an integer n representing the number of steps to reach the top of a staircase. 
// You can climb with either 1 or 2 steps at a time.
// Return the number of distinct ways to climb to the top of the staircase.

#include <iostream>
#include <vector>
using namespace std;

int climbStairsRec(int n) {
    if(n == 1 || n == 2) {
        return n;
    }
    return climbStairsRec(n-1) + climbStairsRec(n-2);
}

int climbingStairsMemo(int n, vector<int>& dp) {
    if(n == 1 || n == 2) {
        return n;
    }
    if(dp[n] != -1) return dp[n];

    return dp[n] = climbingStairsMemo(n-1, dp) + climbingStairsMemo(n-2, dp);
}

int main() {
    cout << climbStairsRec(3) << endl;

    int num = 3;
    vector<int> dp(num+1, -1);
    cout << climbingStairsMemo(num, dp) << endl;

    vector<int> tab(num+1, -1);
    tab[0] = 1;
    tab[1] = 1;
    tab[2] = 2;
    for(int i = 3; i <= num; i++) {
        tab[i] = tab[i-1] + tab[i-2];
    }
    cout << tab[num] << endl;
     
}