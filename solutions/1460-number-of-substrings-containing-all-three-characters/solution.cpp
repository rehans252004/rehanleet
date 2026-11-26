#include <string>

using namespace std;

class Solution {
public:
    int numberOfSubstrings(string s) {
        int n = s.length();
        int count[3] = {0, 0, 0}; // Frequencies of 'a', 'b', 'c' in current window
        int left = 0;
        int ans = 0;

        for (int right = 0; right < n; ++right) {
            ++count[s[right] - 'a'];

            // While the window contains at least one 'a', 'b', and 'c'
            while (count[0] > 0 && count[1] > 0 && count[2] > 0) {
                ans += (n - right);
                --count[s[left] - 'a'];
                ++left;
            }
        }

        return ans;
    }
};
