#include <iostream>
#include <vector>
using namespace std;

int fib(int n) {
    if(n == 1 || n == 2){
        return n;
    }
    return fib(n-1) + fib(n-2); 
}

int fibMemoization(int n, vector<int>& dp) {
    if(n <= 1) {
        return n;
    }

    if(dp[n] != -1) {
        return dp[n];
    }

    return dp[n] = fibMemoization(n-1, dp) + fibMemoization(n-2, dp);
}

int main()
{
    int n = 10;
    cout << fib(n) << endl;
    
    // memoization
    vector<int> dp(n+1, -1);
    cout << fibMemoization(n, dp) << endl;

    // tabulation
    vector<int> tab(n+1, 0);
    tab[0] = 0;
    tab[1] = 1;
    for(int i = 2; i <=n ; ++i) {
        tab[i] = tab[i-1] + tab[i-2];
    }
    cout << tab[n] << endl;

    // Improved tabulation
    int prev2 = 0;
    int prev = 1;
    for(int i = 2; i <= n; i++) {
        int curr = prev + prev2;
        prev2 = prev;
        prev = curr;
    }
    cout << prev << endl;
}