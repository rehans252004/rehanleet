#include <vector>
#include <algorithm>

using namespace std;

class Solution {
public:
    long long maximumSaleItems(vector<vector<int>>& items, int budget) {
        int n = items.size();

        // 1. Count factor frequencies and find global minimum price
        vector<int> freq(n + 1, 0);
        long long minPrice = items[0][1];
        for (const auto& item : items) {
            ++freq[item[0]];
            minPrice = min(minPrice, (long long)item[1]);
        }

        // 2. Count how many items have a factor divisible by f (including itself)
        vector<int> divisibleCount(n + 1, 0);
        for (int f = 1; f <= n; ++f) {
            if (freq[f] == 0) continue;
            for (int mult = f; mult <= n; mult += f) {
                divisibleCount[f] += freq[mult];
            }
        }

        // 3. Pair each item's price with its free-copy capacity (divisibleCount[f] - 1)
        vector<pair<long long, long long>> sortedItems;
        sortedItems.reserve(n);
        for (const auto& item : items) {
            long long cap = divisibleCount[item[0]] - 1;
            if (cap > 0) {
                sortedItems.push_back({item[1], cap});
            }
        }

        // Sort bonus-eligible items by cheapest price first
        sort(sortedItems.begin(), sortedItems.end());

        long long B = budget;
        long long spent = 0;
        long long bonusCopies = 0;

        // Baseline: spend entire budget on the single cheapest item (1 copy per minPrice)
        long long ans = B / minPrice;

        // 4. Greedily add cheapest bonus-eligible copies (each yields 2 items)
        // and fill remaining budget with 1-item copies of minPrice
        for (const auto& [price, cap] : sortedItems) {
            if (spent + price > B) {
                break;
            }

            long long maxTake = min(cap, (B - spent) / price);

            // Evaluate taking maxTake copies
            long long spentAll = spent + maxTake * price;
            long long bonusAll = bonusCopies + maxTake;
            ans = max(ans, 2 * bonusAll + (B - spentAll) / minPrice);

            // Also evaluate maxTake - 1 in case the last copy leaves wasted remainder
            if (maxTake > 1) {
                long long spentPrev = spent + (maxTake - 1) * price;
                long long bonusPrev = bonusCopies + (maxTake - 1);
                ans = max(ans, 2 * bonusPrev + (B - spentPrev) / minPrice);
            }

            spent = spentAll;
            bonusCopies = bonusAll;
        }

        return ans;
    }
};
