#include <string>
#include <vector>
#include <algorithm>

using namespace std;

class Solution {
public:
    string shortestPalindrome(string s) {
        int n = s.length();
        if (n <= 1) {
            return s;
        }

        string rev = s;
        reverse(rev.begin(), rev.end());

        // Separator '#' ensures prefix of s never overlaps into rev
        string temp = s + "#" + rev;
        int m = temp.length();

        // Compute KMP LPS (Longest Prefix Suffix) array
        vector<int> lps(m, 0);
        for (int i = 1; i < m; ++i) {
            int len = lps[i - 1];
            while (len > 0 && temp[i] != temp[len]) {
                len = lps[len - 1];
            }
            if (temp[i] == temp[len]) {
                ++len;
            }
            lps[i] = len;
        }

        // lps.back() is the length of the longest palindromic prefix of s
        int longestPalinPrefix = lps.back();
        return rev.substr(0, n - longestPalinPrefix) + s;
    }
};
