// Design an algorithm to encode a list of strings to a string. 
// The encoded string is then sent over the network and is decoded back to the original list of strings.

/******************************************
Machine 1 (sender) has the function:

String encode(List<String> strs) {
    // ... your code
    return encoded_string;
}
Machine 2 (receiver) has the function:

List<String> decode(String encoded_string) {
    // ... your code
    return decoded_strs;
}
******************************************/

// Approach: Length-Prefixed Encoding
// Prefix each string with its length and a delimiter (like #) that separates the length from the content. 
// Since we always know exactly how many characters to read (the length tells us), 
// the content itself can contain any character — including #, digits, commas, anything — without ambiguity.

// Format: <length>#<string> repeated for each string.

// Example: ["hello", "wor#ld"] → "5#hello6#wor#ld"

// When decoding:

// Read characters until you hit # → that's the length (as a number).
// Read exactly that many characters after the # → that's the string.
// Move to the next length#content block and repeat.

#include <iostream>
#include <vector>
#include <string>
using namespace std;

class Codec {
public:
    // Encodes a list of strings to a single string.
    string encode(vector<string>& strs) {
        string encoded;
        for (const string& s : strs) {
            encoded += to_string(s.size()) + "#" + s;
        }
        return encoded;
    }

    // Decodes a single string back to a list of strings.
    vector<string> decode(string s) {
        vector<string> result;
        int i = 0;
        int n = s.size();

        while (i < n) {
            // Step 1: read the length prefix (digits up to '#')
            int j = i;
            while (s[j] != '#') {
                j++;
            }
            int len = stoi(s.substr(i, j - i));

            // Step 2: read exactly 'len' characters after the '#'
            string str = s.substr(j + 1, len);
            result.push_back(str);

            // Step 3: move past this block
            i = j + 1 + len;
        }

        return result;
    }
};

int main() {
    vector<string> strs = {"hello", "wor#ld", "", "a,b,c", "12#34"};

    Codec codec;
    string encoded = codec.encode(strs);
    cout << "Encoded: " << encoded << endl;

    vector<string> decoded = codec.decode(encoded);
    cout << "Decoded: [ ";
    for (const string& s : decoded) cout << "\"" << s << "\" ";
    cout << "]" << endl;

    return 0;
}