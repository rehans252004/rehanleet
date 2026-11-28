#include <string>
#include <vector>
#include <array>
#include <algorithm>

using namespace std;

class Solution {
    // Prime exponents for digits 0..9: {exp2, exp3, exp5, exp7}
    static constexpr int DIG_EXP[10][4] = {
        {0, 0, 0, 0}, // 0 (unused)
        {0, 0, 0, 0}, // 1
        {1, 0, 0, 0}, // 2
        {0, 1, 0, 0}, // 3
        {2, 0, 0, 0}, // 4
        {0, 0, 1, 0}, // 5
        {1, 1, 0, 0}, // 6
        {0, 0, 0, 1}, // 7
        {3, 0, 0, 0}, // 8
        {0, 2, 0, 0}  // 9
    };

    // Minimum number of non-zero digits needed to satisfy remaining prime counts
    int minDigits(array<int, 4> req) {
        int c2 = max(0, req[0]);
        int c3 = max(0, req[1]);
        int c5 = max(0, req[2]);
        int c7 = max(0, req[3]);

        int digits = (c3 / 2) + (c2 / 3) + c5 + c7;
        c3 %= 2;
        c2 %= 3;

        if (c3 == 1 && c2 >= 1) {
            digits += 1; // Combine one 2 and one 3 into '6'
            c3 = 0;
            c2 -= 1;
        }
        if (c3 > 0) digits += 1; // '3'
        if (c2 > 0) digits += 1; // '2' or '4'

        return digits;
    }

    // Build the lexicographically smallest string of exact length `len` satisfying `req`
    string buildSmallestSuffix(int len, array<int, 4> req) {
        string res(len, '1');
        int idx = len - 1;

        auto consume = [&](int d) {
            res[idx--] = char('0' + d);
            for (int p = 0; p < 4; ++p) {
                req[p] = max(0, req[p] - DIG_EXP[d][p]);
            }
        };

        // Pack largest digits from right to left so smaller digits stay on the left
        while (req[1] >= 2) consume(9);
        while (req[0] >= 3) consume(8);
        while (req[3] >= 1) consume(7);
        while (req[0] >= 1 && req[1] >= 1) consume(6);
        while (req[2] >= 1) consume(5);
        while (req[0] >= 2) consume(4);
        while (req[1] >= 1) consume(3);
        while (req[0] >= 1) consume(2);

        return res;
    }

public:
    string smallestNumber(string num, long long t) {
        // 1. Factorize t over primes {2, 3, 5, 7}
        array<int, 4> totalReq = {0, 0, 0, 0};
        const int primes[4] = {2, 3, 5, 7};
        for (int p = 0; p < 4; ++p) {
            while (t % primes[p] == 0) {
                ++totalReq[p];
                t /= primes[p];
            }
        }
        if (t > 1) {
            return "-1";
        }

        int n = num.size();

        // 2. Replace leftmost '0' and everything after it with '1's (smallest zero-free >= num)
        for (int i = 0; i < n; ++i) {
            if (num[i] == '0') {
                for (int j = i; j < n; ++j) {
                    num[j] = '1';
                }
                break;
            }
        }

        // 3. Precompute remaining prime requirements after prefix num[0..i-1]
        vector<array<int, 4>> remReq(n + 1);
        remReq[0] = totalReq;
        for (int i = 0; i < n; ++i) {
            int d = num[i] - '0';
            for (int p = 0; p < 4; ++p) {
                remReq[i + 1][p] = max(0, remReq[i][p] - DIG_EXP[d][p]);
            }
        }

        // Check if `num` (after zero-removal) already satisfies divisibility
        if (remReq[n][0] == 0 && remReq[n][1] == 0 && remReq[n][2] == 0 && remReq[n][3] == 0) {
            return num;
        }

        // 4. Try incrementing digit at position i from right to left
        for (int i = n - 1; i >= 0; --i) {
            int curDigit = num[i] - '0';
            int suffixLen = n - 1 - i;

            for (int d = curDigit + 1; d <= 9; ++d) {
                array<int, 4> afterD;
                for (int p = 0; p < 4; ++p) {
                    afterD[p] = max(0, remReq[i][p] - DIG_EXP[d][p]);
                }

                if (minDigits(afterD) <= suffixLen) {
                    num[i] = char('0' + d);
                    string suffix = buildSmallestSuffix(suffixLen, afterD);
                    return num.substr(0, i + 1) + suffix;
                }
            }
        }

        // 5. No n-digit answer exists; return smallest number of length max(n + 1, minDigits(totalReq))
        int finalLen = max(n + 1, minDigits(totalReq));
        return buildSmallestSuffix(finalLen, totalReq);
    }
};
