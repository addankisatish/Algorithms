// Approach: Hash Map with Sorted String as Key

// For each string, sort its characters to get a canonical form — 
// all anagrams of each other produce the same sorted string. 
// Use this sorted string as a hash map key, and group original strings under it.

#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>
#include <algorithm>
using namespace std;

class Solution {
public:
    vector<vector<string>> groupAnagrams(vector<string>& strs) {
        unordered_map<string, vector<string>> groups;

        for (const string& s : strs) {
            string key = s;
            sort(key.begin(), key.end());   // canonical form
            groups[key].push_back(s);
        }

        vector<vector<string>> result;
        for (auto& [key, group] : groups) {
            result.push_back(group);
        }

        return result;
    }
};

class Solution2 {
public:
    vector<vector<string>> groupAnagrams(vector<string>& strs) {
        unordered_map<string, vector<string>> groups;

        for (const string& s : strs) {
            vector<int> count(26, 0);
            for (char c : s) count[c - 'a']++;

            string key;
            for (int i = 0; i < 26; i++) {
                if (count[i] > 0) {
                    key += ('a' + i);
                    key += to_string(count[i]);
                }
            }

            groups[key].push_back(s);
        }

        vector<vector<string>> result;
        for (auto& [key, group] : groups) {
            result.push_back(group);
        }

        return result;
    }
};

int main() {
    vector<string> strs = {"eat", "tea", "tan", "ate", "nat", "bat"};

    Solution sol;
    vector<vector<string>> result = sol.groupAnagrams(strs);

    for (const auto& group : result) {
        cout << "[ ";
        for (const string& s : group) cout << s << " ";
        cout << "]" << endl;
    }

    Solution2 sol2;
    vector<vector<string>> result2 = sol2.groupAnagrams(strs);

    for (const auto& group : result2) {
        cout << "[ ";
        for (const string& s : group) cout << s << " ";
        cout << "]" << endl;
    }

    return 0;
}