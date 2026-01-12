#include <iostream>
#include <string>
#include <vector>
using namespace std;

class Solution {
public:
    bool validWordAbbreviation(string word, string abbr) {
        int i = 0;  // Pointer for word
        int j = 0;  // Pointer for abbr
        
        while (i < word.length() && j < abbr.length()) {
            if (isalpha(abbr[j])) {
                // If it's a letter, it must match
                if (word[i] != abbr[j]) {
                    return false;
                }
                i++;
                j++;
            } else if (isdigit(abbr[j])) {
                // If it's a digit, check for leading zero
                if (abbr[j] == '0') {
                    return false;  // Leading zeros are not allowed
                }
                
                // Build the number
                int num = 0;
                while (j < abbr.length() && isdigit(abbr[j])) {
                    num = num * 10 + (abbr[j] - '0');
                    j++;
                }
                i += num;
            } else {
                return false;
            }
        }
        
        // Both pointers should be at the end
        return i == word.length() && j == abbr.length();
    }
};

int main() {
    Solution solution;
    
    // Test cases: (word, abbr, expected_result)
    vector<tuple<string, string, bool>> testCases = {
        {"internationalization", "i12iz4n", true},
        {"apple", "a2e", false},
        {"substitution", "s10n", true},
        {"substitution", "sub4u4", true},
        {"substitution", "12", true},
        {"substitution", "su3i1u2on", true},
        {"substitution", "s55n", false},
        {"substitution", "s010n", false},
        {"substitution", "s0ubstitution", false},
        {"a", "2", false},
        {"a", "1", true},
        {"word", "4", true},
    };
    
    int passed = 0;
    int total = testCases.size();
    
    cout << "Running test cases for LeetCode 408: Valid Word Abbreviation\n";
    cout << "============================================================\n\n";
    
    for (int i = 0; i < testCases.size(); i++) {
        string word = get<0>(testCases[i]);
        string abbr = get<1>(testCases[i]);
        bool expected = get<2>(testCases[i]);
        bool result = solution.validWordAbbreviation(word, abbr);
        
        string status = (result == expected) ? "PASS" : "FAIL";
        if (result == expected) {
            passed++;
        }
        
        cout << "Test " << (i + 1) << ": " << status << "\n";
        cout << "  Word: \"" << word << "\"\n";
        cout << "  Abbr: \"" << abbr << "\"\n";
        cout << "  Expected: " << (expected ? "true" : "false") << "\n";
        cout << "  Got:      " << (result ? "true" : "false") << "\n";
        
        if (result != expected) {
            cout << "  ❌ MISMATCH!\n";
        }
        cout << "\n";
    }
    
    cout << "============================================================\n";
    cout << "Results: " << passed << "/" << total << " tests passed\n";
    
    return 0;
}
