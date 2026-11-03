#include <iostream>
#include <vector>
using namespace std;

int maxProfit(vector<int>& prices) {
    int maxProfit = INT_MIN;
    int bestBuySoFar = prices[0];

    for(int i = 1; i < prices.size(); i++) {
        if(prices[i] > bestBuySoFar) {
            maxProfit = max(maxProfit, prices[i]-bestBuySoFar);
        }
        bestBuySoFar = min(bestBuySoFar, prices[i]);
    }
    return maxProfit;
}

int main() {
    vector<int> prices = {7, 1, 5, 3, 6, 4};
    cout << maxProfit(prices) << endl;
}