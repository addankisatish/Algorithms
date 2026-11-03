/*************************

Problem: fruits[i] is the type of fruit on tree i. 
You have two baskets, and each holds only one type (unlimited quantity). 
Starting at any tree, you pick one fruit from every tree moving right and must stop when a tree's fruit won't fit.
Return the maximum number of fruits you can pick.

Idea: Picking from consecutive trees means a contiguous subarray, and two baskets means at most 2 distinct types. 

State: unordered_map<int,int> basket (type → count in window)
add: basket[fruits[r]]++
invalid when: basket.size() > 2
remove: if (--basket[fruits[l]] == 0) basket.erase(fruits[l]), then l++
update: best = max(best, r - l + 1)

With a map, size() is the distinct count, so you erase a type when its count hits zero and no separate distinct variable is needed.
 
**************************/

#include <iostream>
#include <unordered_map>
#include <vector>
using namespace std;

int totalFruitBySlidingWindow(vector<int>& fruits) {
    int n = fruits.size();
    unordered_map<int, int> basket;          // fruit type -> count in window
    int l = 0, best = 0;

    for (int r = 0; r < n; ++r) {
        basket[fruits[r]]++;                 // 1. add the right fruit

        while (basket.size() > 2) {          // 2. more than 2 types: shrink
            if (--basket[fruits[l]] == 0) basket.erase(fruits[l]);
            l++;
        }

        best = max(best, r - l + 1);         // 3. window is valid, record
    }
    return best;
}

int main() {
    vector<int> t1 = {1, 2, 1};
    cout << totalFruitBySlidingWindow(t1) << "\n";   // expected 3

    vector<int> t2 = {0, 1, 2, 2};
    cout << totalFruitBySlidingWindow(t2) << "\n";   // expected 3 ([1,2,2])

    vector<int> t3 = {1, 2, 3, 2, 2};
    cout << totalFruitBySlidingWindow(t3) << "\n";   // expected 4 ([2,3,2,2])

    vector<int> t4 = {3, 3, 3, 1, 2, 1, 1, 2, 3, 3, 4};
    cout << totalFruitBySlidingWindow(t4) << "\n";   // expected 5 ([1,2,1,1,2])

    vector<int> t5 = {7};
    cout << totalFruitBySlidingWindow(t5) << "\n";   // expected 1
    return 0;
}