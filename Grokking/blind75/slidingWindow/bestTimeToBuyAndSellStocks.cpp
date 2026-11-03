#include <iostream>
#include <vector>
using namespace std;

int maxProfit(vector<int>& prices) {
    int maxprofit = 0;
    int bestSoFar = prices[0];
    for(int i = 1; i < prices.size(); ++i) {
        if(prices[i] > bestSoFar) {
            maxprofit = max(maxprofit, prices[i]-bestSoFar);
        }
        bestSoFar = min(prices[i], bestSoFar);
    }
    return maxprofit;
}

int main() {
    vector<int> prices = {10,1,5,6,7,1};
    cout << maxProfit(prices);
    cout << endl;
}