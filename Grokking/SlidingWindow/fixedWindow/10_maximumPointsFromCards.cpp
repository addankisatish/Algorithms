// Given N cards arranged in a row, each card has an associated score denoted by the cardScore array.
// Choose exactly k cards. In each step, a card can be chosen either from the beginning or the end of the row.
// The score is the sum of the scores of the chosen cards.
// Return the maximum score that can be obtained.

#include <vector>
#include <algorithm>

long long maxScore(const std::vector<int>& cardScore, int k) {
    int n = cardScore.size();

    // Take the first k cards.
    long long cur = 0;
    for (int i = 0; i < k; ++i) cur += cardScore[i];

    long long best = cur;

    // Swap front cards for back cards one at a time.
    for (int i = 1; i <= k; ++i) {
        cur -= cardScore[k - i];      // drop the last card from the front part
        cur += cardScore[n - i];      // add the next card from the back
        best = std::max(best, cur);
    }
    return best;
}