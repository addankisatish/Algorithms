// Recurrence: same skip/take shape as 0/1 Knapsack, but the "take" branch stays at the same idx 
// instead of moving to idx-1 — because the supply is infinite, using a coin doesn't use it up:

// f(idx, amount) = min( f(idx-1, amount), 1 + f(idx, amount - coins[idx]) ) (only if coins[idx] <= amount)
// Base cases: f(*, 0) = 0 (no coins needed for amount 0), and f(0, amount) = amount/coins[0] if divisible, 
// else impossible (INT_MAX sentinel).

#include <bits/stdc++.h>
using namespace std;

// ---------- 1. Recursion ----------
int solveRec(int idx, int amount, vector<int>& coins) {
    if (amount == 0) return 0;
    if (idx == 0) {
        return (amount % coins[0] == 0) ? amount / coins[0] : INT_MAX;
    }
    int notTake = solveRec(idx - 1, amount, coins);
    int take = INT_MAX;
    if (coins[idx] <= amount) {
        int sub = solveRec(idx, amount - coins[idx], coins);   // same idx -- reuse allowed
        if (sub != INT_MAX) take = 1 + sub;                    // guard before adding to sentinel
    }
    return min(notTake, take);
}
int minCoinsRecursive(vector<int>& coins, int amount) {
    int n = coins.size();
    int r = solveRec(n - 1, amount, coins);
    return r == INT_MAX ? -1 : r;
}

// ---------- 2. Memoization (top-down) ----------
int solveMemo(int idx, int amount, vector<int>& coins, vector<vector<int>>& dp) {
    if (amount == 0) return 0;
    if (idx == 0) {
        return (amount % coins[0] == 0) ? amount / coins[0] : INT_MAX;
    }
    if (dp[idx][amount] != -1) return dp[idx][amount];

    int notTake = solveMemo(idx - 1, amount, coins, dp);
    int take = INT_MAX;
    if (coins[idx] <= amount) {
        int sub = solveMemo(idx, amount - coins[idx], coins, dp);
        if (sub != INT_MAX) take = 1 + sub;
    }
    return dp[idx][amount] = min(notTake, take);
}
int minCoinsMemo(vector<int>& coins, int amount) {
    int n = coins.size();
    vector<vector<int>> dp(n, vector<int>(amount + 1, -1));
    int r = solveMemo(n - 1, amount, coins, dp);
    return r == INT_MAX ? -1 : r;
}

// ---------- 3. Tabulation (bottom-up, 2D) ----------
int minCoinsTabulation(vector<int>& coins, int amount) {
    int n = coins.size();
    vector<vector<int>> dp(n, vector<int>(amount + 1, INT_MAX));

    for (int amt = 0; amt <= amount; amt++) {
        dp[0][amt] = (amt % coins[0] == 0) ? amt / coins[0] : INT_MAX;
    }

    for (int idx = 1; idx < n; idx++) {
        for (int amt = 0; amt <= amount; amt++) {
            int notTake = dp[idx - 1][amt];
            int take = INT_MAX;
            if (coins[idx] <= amt && dp[idx][amt - coins[idx]] != INT_MAX) {
                take = 1 + dp[idx][amt - coins[idx]];   // same row -- reuse allowed
            }
            dp[idx][amt] = min(notTake, take);
        }
    }
    int r = dp[n - 1][amount];
    return r == INT_MAX ? -1 : r;
}

// ---------- 4. Space-optimized: single 1D array, FORWARD pass ----------
// This problem allows reuse, so we deliberately want dp[amt - coins[idx]] to
// reflect an update ALREADY made earlier in THIS SAME forward pass -- that's
// what makes multiple uses of the same coin possible. Iterating forward on
// one shared array is what gives you that reuse; iterating backward, like
// 0/1 Knapsack needs, would prevent it.
int minCoinsOptimized(vector<int>& coins, int amount) {
    int n = coins.size();
    vector<int> dp(amount + 1, INT_MAX);
    dp[0] = 0;

    for (int idx = 0; idx < n; idx++) {
        for (int amt = coins[idx]; amt <= amount; amt++) {
            if (dp[amt - coins[idx]] != INT_MAX) {
                dp[amt] = min(dp[amt], dp[amt - coins[idx]] + 1);
            }
        }
    }
    return dp[amount] == INT_MAX ? -1 : dp[amount];
}

int main() {
    vector<int> coins = {1, 2, 5};
    int amount = 11;

    auto c1=coins, c2=coins, c3=coins, c4=coins;

    cout << "coins = [1,2,5], amount = " << amount << endl;
    cout << "Recursive:        " << minCoinsRecursive(c1, amount) << endl;
    cout << "Memoization:      " << minCoinsMemo(c2, amount) << endl;
    cout << "Tabulation:       " << minCoinsTabulation(c3, amount) << endl;
    cout << "Space-optimized:  " << minCoinsOptimized(c4, amount) << endl;

    return 0;
}