#include <string>
#include <array>

using namespace std;

class Solution {
public:
    int distinctSubseqII(string s) {
        const int MOD = 1e9 + 7;
        array<long long, 26> endsWith{};
        long long total = 0;

        for (char ch : s) {
            int c = ch - 'a';
            long long prev = endsWith[c];
            endsWith[c] = (total + 1) % MOD;
            total = (total + endsWith[c] - prev + MOD) % MOD;
        }

        return static_cast<int>(total);
    }
};
