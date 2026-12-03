class Solution {
public:
    string lexPalindromicPermutation(string s, string target) {
        int n = s.size();
        vector<int> freq(26, 0);
        for (char c : s) {
            freq[c - 'a']++;
        }

        // Verify palindrome feasibility and extract half-counts + middle character
        string midStr = "";
        vector<int> halfFreq(26, 0);
        for (int c = 0; c < 26; c++) {
            if (freq[c] % 2 == 1) {
                if (!midStr.empty()) return ""; // More than one odd frequency
                midStr.push_back('a' + c);
            }
            halfFreq[c] = freq[c] / 2;
        }

        int m = n / 2;
        auto buildPalindrome = [&](const string& leftHalf) {
            string rightHalf = leftHalf;
            reverse(rightHalf.begin(), rightHalf.end());
            return leftHalf + midStr + rightHalf;
        };

        // Try matching target[0..i-1] and diverging (or staying equal at i == m) from right to left
        for (int i = m; i >= 0; i--) {
            vector<int> rem = halfFreq;
            string leftHalf;
            leftHalf.reserve(m);
            bool prefixPossible = true;

            for (int j = 0; j < i; j++) {
                int idx = target[j] - 'a';
                if (rem[idx] == 0) {
                    prefixPossible = false;
                    break;
                }
                rem[idx]--;
                leftHalf.push_back(target[j]);
            }

            if (!prefixPossible) continue;

            if (i == m) {
                string candidate = buildPalindrome(leftHalf);
                if (candidate > target) return candidate;
            } else {
                // Pick smallest available character strictly greater than target[i]
                int startChar = (target[i] - 'a') + 1;
                for (int c = startChar; c < 26; c++) {
                    if (rem[c] > 0) {
                        rem[c]--;
                        leftHalf.push_back('a' + c);

                        // Fill remaining slots with smallest characters in ascending order
                        for (int k = 0; k < 26; k++) {
                            leftHalf.append(rem[k], 'a' + k);
                        }

                        return buildPalindrome(leftHalf);
                    }
                }
            }
        }

        return "";
    }
};
