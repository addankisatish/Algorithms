// you are managing a product development team, and the latest release has failed quality checks. 
// Because each version is built on top of the previous one, 
// once a version is bad, every version after it is also bad.

// You are given an array of n versions [1, 2, 3, ... n], 
// task is to determine the first version in this sequence 
// that is bad—the version that causes all later versions to be bad as well.

#include <iostream>
#include <vector>
using namespace std;

class BadVersion {
protected:
    // Store the first bad version
    int bad;

public:
    BadVersion(int b) : bad(b) {}

    bool isBadVersion(int version) {
        
        // Return true if version is bad
        return version >= bad;
    }
};

class Solution : public BadVersion {
public:
    Solution(int v) : BadVersion(v) {}

    int FirstBadVersion(int n) {
        // Start of the range
        int first = 1;

        // End of the range
        int last = n;

        // Perform binary search
        while (first <= last) {
            // Calculate the middle version
            int mid = first + (last - first) / 2;

            // Check if the middle version is bad
            if (isBadVersion(mid)) {
                // If bad, move the search to the left half
                last = mid - 1;
            } else {
                // If not bad, move the search to the right half
                first = mid + 1;
            }
        }

        // Return the first bad version found
        return first;
    }
};

// Driver code
int main() {
    vector<int> versions = {6, 8, 9, 11, 8};
    vector<int> bad_versions = {3, 5, 1, 11, 4};

    for (size_t i = 0; i < versions.size(); i++) {
        Solution solution(bad_versions[i]);
        cout << i + 1 << ".\tNumber of versions: " << versions[i] << endl;
        cout << "\n\tFirst bad version: " << solution.FirstBadVersion(versions[i]) << endl;
        cout << string(100, '-') << endl;
    }

    return 0;
}