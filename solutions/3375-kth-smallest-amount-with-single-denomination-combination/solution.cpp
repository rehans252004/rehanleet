#include <vector>
#include <numeric>
#include <algorithm>

using namespace std;

class Solution {
public:
    long long findKthSmallest(vector<int>& coins, int k) {
        // 1. Sort and remove coins that are multiples of smaller coins
        sort(coins.begin(), coins.end());
        vector<long long> filtered;
        for (int c : coins) {
            bool redundant = false;
            for (long long prev : filtered) {
                if (c % prev == 0) {
                    redundant = true;
                    break;
                }
            }
            if (!redundant) {
                filtered.push_back(c);
            }
        }

        int m = filtered.size();
        int totalMasks = 1 << m;

        // 2. Precompute {signed_multiplier, lcm_value} for every non-empty subset
        vector<pair<int, long long>> subsets;
        subsets.reserve(totalMasks - 1);

        for (int mask = 1; mask < totalMasks; ++mask) {
            long long curLcm = 1;
            int bits = 0;
            for (int i = 0; i < m; ++i) {
                if (mask & (1 << i)) {
                    curLcm = lcm(curLcm, filtered[i]);
                    ++bits;
                }
            }
            int sign = (bits % 2 == 1) ? 1 : -1;
            subsets.push_back({sign, curLcm});
        }

        // Helper: count distinct positive multiples <= x
        auto countAtMost = [&](long long x) -> long long {
            long long total = 0;
            for (const auto& [sign, l] : subsets) {
                total += sign * (x / l);
            }
            return total;
        };

        // 3. Binary search for the smallest x with countAtMost(x) >= k
        long long low = 1;
        long long high = filtered[0] * 1LL * k;
        long long ans = high;

        while (low <= high) {
            long long mid = low + (high - low) / 2;
            if (countAtMost(mid) >= k) {
                ans = mid;
                high = mid - 1;
            } else {
                low = mid + 1;
            }
        }

        return ans;
    }
};
