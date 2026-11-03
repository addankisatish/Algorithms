// Problem: count the number of distinct combinations 
// (order doesn't matter — {1,2,2} and {2,1,2} are the same combination) of coin denominations 
// that sum to amount, with unlimited supply of each denomination.

// Recurrence: same "take stays at the same idx" trick as Minimum Coins (since supply is infinite), 
// but summing counts instead of taking a min:

// f(idx, amount) = f(idx-1, amount) + f(idx, amount - coins[idx]) 
// (the second term only if coins[idx] <= amount)

// Base cases: f(*, 0) = 1 (exactly one way to make 0 — use nothing), and 
// f(0, amount) = 1 if amount is divisible by coins[0], else 0 
// (with only one denomination, repeating it is the only option).

#include <bits/stdc++.h>
using namespace std;

// ---------- 1. Recursion ----------
long long solveRec(int idx, int amount, vector<int>& coins) {
    if (amount == 0) return 1;
    if (idx == 0) {
        return (amount % coins[0] == 0) ? 1 : 0;
    }
    long long notTake = solveRec(idx - 1, amount, coins);
    long long take = 0;
    if (coins[idx] <= amount) {
        take = solveRec(idx, amount - coins[idx], coins);   // same idx -- reuse allowed
    }
    return notTake + take;
}
long long countCoinsRecursive(vector<int>& coins, int amount) {
    int n = coins.size();
    return solveRec(n - 1, amount, coins);
}

// ---------- 2. Memoization (top-down) ----------
long long solveMemo(int idx, int amount, vector<int>& coins, vector<vector<long long>>& dp) {
    if (amount == 0) return 1;
    if (idx == 0) {
        return (amount % coins[0] == 0) ? 1 : 0;
    }
    if (dp[idx][amount] != -1) return dp[idx][amount];

    long long notTake = solveMemo(idx - 1, amount, coins, dp);
    long long take = 0;
    if (coins[idx] <= amount) {
        take = solveMemo(idx, amount - coins[idx], coins, dp);
    }
    return dp[idx][amount] = notTake + take;
}
long long countCoinsMemo(vector<int>& coins, int amount) {
    int n = coins.size();
    vector<vector<long long>> dp(n, vector<long long>(amount + 1, -1));
    return solveMemo(n - 1, amount, coins, dp);
}

// ---------- 3. Tabulation (bottom-up, 2D) ----------
long long countCoinsTabulation(vector<int>& coins, int amount) {
    int n = coins.size();
    vector<vector<long long>> dp(n, vector<long long>(amount + 1, 0));

    for (int amt = 0; amt <= amount; amt++) {
        dp[0][amt] = (amt % coins[0] == 0) ? 1 : 0;
    }

    for (int idx = 1; idx < n; idx++) {
        for (int amt = 0; amt <= amount; amt++) {
            long long notTake = dp[idx - 1][amt];
            long long take = (coins[idx] <= amt) ? dp[idx][amt - coins[idx]] : 0;  // same row
            dp[idx][amt] = notTake + take;
        }
    }
    return dp[n - 1][amount];
}

// ---------- 4. Space-optimized: single 1D array, FORWARD pass ----------
long long countCoinsOptimized(vector<int>& coins, int amount) {
    int n = coins.size();
    vector<long long> dp(amount + 1, 0);
    dp[0] = 1;

    for (int idx = 0; idx < n; idx++) {
        for (int amt = coins[idx]; amt <= amount; amt++) {
            dp[amt] += dp[amt - coins[idx]];
        }
    }
    return dp[amount];
}

int main() {
    vector<int> coins = {1, 2, 5};
    int amount = 5;

    auto c1=coins, c2=coins, c3=coins, c4=coins;

    cout << "coins = [1,2,5], amount = " << amount << endl;
    cout << "Recursive:        " << countCoinsRecursive(c1, amount) << endl;
    cout << "Memoization:      " << countCoinsMemo(c2, amount) << endl;
    cout << "Tabulation:       " << countCoinsTabulation(c3, amount) << endl;
    cout << "Space-optimized:  " << countCoinsOptimized(c4, amount) << endl;

    return 0;
}