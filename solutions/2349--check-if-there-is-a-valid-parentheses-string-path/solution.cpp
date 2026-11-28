#include <vector>
#include <bitset>

using namespace std;

class Solution {
public:
    bool hasValidPath(vector<vector<char>>& grid) {
        int m = grid.size();
        int n = grid[0].size();
        int pathLen = m + n - 1;

        // Valid parentheses strings must have even length, start with '(', and end with ')'
        if (pathLen % 2 != 0 || grid[0][0] == ')' || grid[m - 1][n - 1] == '(') {
            return false;
        }

        // dp[c] holds a bitset of valid open-parenthesis balances at column c of the current row
        vector<bitset<105>> dp(n);
        dp[0].set(1); // Starting at (0, 0) with '(' gives balance = 1

        for (int r = 0; r < m; ++r) {
            for (int c = 0; c < n; ++c) {
                if (r == 0 && c == 0) {
                    continue;
                }

                bitset<105> prev;
                if (r > 0) prev |= dp[c];     // From top (r - 1, c)
                if (c > 0) prev |= dp[c - 1]; // From left (r, c - 1)

                if (grid[r][c] == '(') {
                    dp[c] = (prev << 1);
                } else {
                    dp[c] = (prev >> 1);
                }
            }
        }

        // Valid if balance 0 is reachable at (m - 1, n - 1)
        return dp[n - 1].test(0);
    }
};
