class Solution {
public:
    vector<int> validSequence(string word1, string word2) {
        int n = word1.size();
        int m = word2.size();

        // maxSuffixMatch[i] = max length of suffix of word2 matched as an exact
        // subsequence within word1[i ... n-1]
        vector<int> maxSuffixMatch(n + 1, 0);
        int j = m - 1;
        for (int i = n - 1; i >= 0; i--) {
            if (j >= 0 && word1[i] == word2[j]) {
                j--;
            }
            maxSuffixMatch[i] = m - 1 - j;
        }

        vector<int> ans;
        ans.reserve(m);
        bool usedMismatch = false;
        j = 0;

        for (int i = 0; i < n && j < m; i++) {
            if (word1[i] == word2[j]) {
                ans.push_back(i);
                j++;
            } else if (!usedMismatch && maxSuffixMatch[i + 1] >= m - 1 - j) {
                usedMismatch = true;
                ans.push_back(i);
                j++;
            }
        }

        if (ans.size() < m) {
            return {};
        }

        return ans;
    }
};
