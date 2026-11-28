#include <vector>
#include <array>
#include <algorithm>

using namespace std;

class Solution {
public:
    vector<int> maximumWeight(vector<vector<int>>& intervals) {
        int n = intervals.size();

        // Store {left, right, weight, original_index}
        vector<array<int, 4>> arr(n);
        for (int i = 0; i < n; ++i) {
            arr[i] = {intervals[i][0], intervals[i][1], intervals[i][2], i};
        }

        // Sort by start time ascending
        sort(arr.begin(), arr.end(), [](const auto& a, const auto& b) {
            return a[0] < b[0];
        });

        // dp[i][k] = {max_weight, best_indices} using intervals from index i..n-1 with at most k picks
        vector<vector<pair<long long, vector<int>>>> dp(
            n + 1, vector<pair<long long, vector<int>>>(5, {0, {}})
        );

        for (int i = n - 1; i >= 0; --i) {
            // Find the first interval starting strictly after arr[i]'s end time (arr[i][1])
            int nextIdx = upper_bound(
                arr.begin() + i + 1, arr.end(), arr[i][1],
                [](int endTime, const array<int, 4>& interval) {
                    return endTime < interval[0];
                }
            ) - arr.begin();

            for (int k = 1; k <= 4; ++k) {
                // Option 1: Skip interval i
                auto best = dp[i + 1][k];

                // Option 2: Take interval i and combine with optimal (k - 1) picks from nextIdx
                long long takeWeight = arr[i][2] + dp[nextIdx][k - 1].first;
                vector<int> takeIndices = dp[nextIdx][k - 1].second;
                takeIndices.push_back(arr[i][3]);
                sort(takeIndices.begin(), takeIndices.end());

                if (takeWeight > best.first ||
                    (takeWeight == best.first && takeIndices < best.second)) {
                    best = {takeWeight, takeIndices};
                }

                dp[i][k] = move(best);
            }
        }

        return dp[0][4].second;
    }
};
