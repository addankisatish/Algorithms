#include <iostream>
#include <vector>
using namespace std;

vector<int> findAnagrams(string s, string p) {
    vector<int> result;
    int sLen = s.length(), pLen = p.length();
    if (sLen < pLen) return result;

    vector<int> pCount(26, 0), windowCount(26, 0);

    for (int i = 0; i < pLen; i++) {
        pCount[p[i] - 'a']++;
        windowCount[s[i] - 'a']++;
    }

    if (pCount == windowCount) result.push_back(0);

    for (int i = pLen; i < sLen; i++) {
        windowCount[s[i] - 'a']++;
        windowCount[s[i - pLen] - 'a']--;
        if (pCount == windowCount) {
            result.push_back(i - pLen + 1);
        }
    }
    return result;
}

int main() {
    auto print = [](vector<int> v) {
        cout << "[";
        for (int i = 0; i < (int)v.size(); i++) cout << (i ? ", " : "") << v[i];
        cout << "]\n";
    };

    print(findAnagrams("cbaebabacd", "abc"));  // expected [0, 6]
    print(findAnagrams("abab", "ab"));         // expected [0, 1, 2]
    print(findAnagrams("a", "ab"));            // expected []
    return 0;
}