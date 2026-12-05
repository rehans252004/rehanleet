class Solution {
public:
    int uniquePaths(vector<vector<int>>& grid) {
        const int MOD = 1e9 + 7;
        int m = grid.size();
        int n = grid[0].size();

        // dp[r][c][0]: ways from (r, c) when entered via a RIGHT move
        // dp[r][c][1]: ways from (r, c) when entered via a DOWN move
        vector<vector<array<int, 2>>> dp(m + 1, vector<array<int, 2>>(n + 1, {0, 0}));

        dp[m - 1][n - 1][0] = 1;
        dp[m - 1][n - 1][1] = 1;

        for (int r = m - 1; r >= 0; r--) {
            for (int c = n - 1; c >= 0; c--) {
                if (r == m - 1 && c == n - 1) continue;

                if (grid[r][c] == 1) {
                    // Entered moving right -> forced down into (r + 1, c)
                    dp[r][c][0] = dp[r + 1][c][1];
                    // Entered moving down -> forced right into (r, c + 1)
                    dp[r][c][1] = dp[r][c + 1][0];
                } else {
                    // Empty cell: can choose either right or down
                    int ways = (dp[r][c + 1][0] + dp[r + 1][c][1]) % MOD;
                    dp[r][c][0] = ways;
                    dp[r][c][1] = ways;
                }
            }
        }

        // At (0, 0) (which is guaranteed to be 0), both entry directions hold the same total
        return dp[0][0][0];
    }
};
