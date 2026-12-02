class Solution {
public:
    int numOfSubarrays(vector<int>& arr) {
        const int MOD = 1e9 + 7;
        long long total = 0;
        int evenCount = 1; // Empty prefix sum (0) is even
        int oddCount = 0;
        int prefixParity = 0;

        for (int num : arr) {
            prefixParity ^= (num & 1);
            if (prefixParity == 1) {
                total = (total + evenCount) % MOD;
                oddCount++;
            } else {
                total = (total + oddCount) % MOD;
                evenCount++;
            }
        }

        return static_cast<int>(total);
    }
};
