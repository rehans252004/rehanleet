#include <vector>
#include <algorithm>

using namespace std;

class Solution {
    struct Entry {
        int sum;
        int val;
        int origIdx;
    };

    int digitSum(int x) {
        int s = 0;
        while (x > 0) {
            s += x % 10;
            x /= 10;
        }
        return s;
    }

public:
    int minSwaps(vector<int>& nums) {
        int n = nums.size();
        vector<Entry> arr(n);

        for (int i = 0; i < n; ++i) {
            arr[i] = {digitSum(nums[i]), nums[i], i};
        }

        // Sort by digit sum ascending, breaking ties by smaller value
        sort(arr.begin(), arr.end(), [](const Entry& a, const Entry& b) {
            if (a.sum != b.sum) {
                return a.sum < b.sum;
            }
            return a.val < b.val;
        });

        // Count swaps via permutation cycle decomposition
        vector<bool> vis(n, false);
        int swaps = 0;

        for (int i = 0; i < n; ++i) {
            if (vis[i] || arr[i].origIdx == i) {
                continue;
            }

            int cycleLen = 0;
            int curr = i;
            while (!vis[curr]) {
                vis[curr] = true;
                curr = arr[curr].origIdx;
                ++cycleLen;
            }

            swaps += cycleLen - 1;
        }

        return swaps;
    }
};
