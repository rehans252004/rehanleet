class Solution {
public:
    int numDistinct(string s, string t) {
        int n = s.length();
        int m = t.length();
        if (n < m) return 0;

        vector<unsigned long long> dp(m + 1, 0);
        dp[0] = 1; // Empty target t can be formed in 1 way

        for (int i = 0; i < n; i++) {
            for (int j = m; j >= 1; j--) {
                if (s[i] == t[j - 1]) {
                    dp[j] += dp[j - 1];
                }
            }
        }

        return static_cast<int>(dp[m]);
    }
};
