#include <vector>
#include <algorithm>

using namespace std;

class Solution {
public:
    int maximumSaleItems(vector<vector<int>>& items, int budget) {
        int n = items.size();
        const int MAX_FACTOR = 1500;

        // 1. Count frequency of each factor and track cheapest item price
        vector<int> freq(MAX_FACTOR + 1, 0);
        int minPrice = budget + 1;
        for (const auto& item : items) {
            ++freq[item[0]];
            minPrice = min(minPrice, item[1]);
        }

        // 2. Count how many items have a factor divisible by f (including itself)
        vector<int> divisibleCount(MAX_FACTOR + 1, 0);
        for (int f = 1; f <= MAX_FACTOR; ++f) {
            if (freq[f] == 0) continue;
            for (int mult = f; mult <= MAX_FACTOR; mult += f) {
                divisibleCount[f] += freq[mult];
            }
        }

        // 3. 0/1 Knapsack for buying at least 1 copy of each item i
        vector<int> dp(budget + 1, 0);
        for (int i = 0; i < n; ++i) {
            int f = items[i][0];
            int p = items[i][1];
            int firstCopyGain = divisibleCount[f];

            for (int b = budget; b >= p; --b) {
                dp[b] = max(dp[b], dp[b - p] + firstCopyGain);
            }
        }

        // 4. Spend any remaining budget on extra copies of the cheapest item
        int ans = 0;
        for (int b = 0; b <= budget; ++b) {
            int remaining = budget - b;
            int extraCopies = remaining / minPrice;
            ans = max(ans, dp[b] + extraCopies);
        }

        return ans;
    }
};
