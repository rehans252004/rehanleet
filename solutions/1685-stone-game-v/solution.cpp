class Solution {
public:
    int stoneGameV(vector<int>& stoneValue) {
        int n = stoneValue.size();
        vector<int> prefix(n + 1, 0);
        for (int i = 0; i < n; i++) {
            prefix[i + 1] = prefix[i] + stoneValue[i];
        }

        vector<vector<int>> dp(n, vector<int>(n, 0));
        vector<vector<int>> maxLeft(n, vector<int>(n, 0));
        vector<vector<int>> maxRight(n, vector<int>(n, 0));

        for (int i = 0; i < n; i++) {
            maxLeft[i][i] = stoneValue[i];
            maxRight[i][i] = stoneValue[i];
        }

        for (int len = 2; len <= n; len++) {
            int mid = 0;
            for (int i = 0; i + len <= n; i++) {
                int j = i + len - 1;
                if (mid < i) mid = i;

                int total = prefix[j + 1] - prefix[i];
                while (mid + 1 < j && (prefix[mid + 2] - prefix[i]) * 2 <= total) {
                    mid++;
                }

                int leftSum = prefix[mid + 1] - prefix[i];
                if (leftSum * 2 > total) {
                    // Even a single element stoneValue[i] exceeds half of total
                    dp[i][j] = maxRight[i + 1][j];
                } else if (leftSum * 2 == total) {
                    dp[i][j] = max(maxLeft[i][mid], maxRight[mid + 1][j]);
                } else {
                    dp[i][j] = maxLeft[i][mid];
                    if (mid + 2 <= j) {
                        dp[i][j] = max(dp[i][j], maxRight[mid + 2][j]);
                    }
                }

                maxLeft[i][j] = max(maxLeft[i][j - 1], total + dp[i][j]);
                maxRight[i][j] = max(maxRight[i + 1][j], total + dp[i][j]);
            }
        }

        return dp[0][n - 1];
    }
};
