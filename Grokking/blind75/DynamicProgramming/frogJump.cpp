#include <iostream>
#include <vector>
using namespace std;

int frogJumpRec(int n, vector<int>& heights) {
    if(n == 0) return 0;

    int oneJump = frogJumpRec(n-1, heights) + abs(heights[n] - heights[n-1]);
    int twoJump = INT_MAX;
    if(n > 1) {
        twoJump = frogJumpRec(n-2, heights) + abs(heights[n] - heights[n-2]);
    }
    return min(oneJump, twoJump);
}

int frogJumpMemo(int n, vector<int>& heights, vector<int>& dp) {
    if(n == 0) return 0;

    if(dp[n]  != -1) {return dp[n];}
    int oneJump = frogJumpMemo(n-1, heights, dp) + abs(heights[n] - heights[n-1]);
    int twoJump = INT_MAX;
    if(n > 1) {
        twoJump = frogJumpMemo(n-2, heights, dp) + abs(heights[n] - heights[n-2]);
    }
    return dp[n] = min(oneJump, twoJump);
}


int main() {
    vector<int> heights = {20, 30, 40, 20};
    int n = heights.size();
    cout << frogJumpRec(n-1, heights) << endl;

    vector<int> dp(n+1, -1);
    cout << frogJumpMemo(n-1, heights, dp) << endl;
}