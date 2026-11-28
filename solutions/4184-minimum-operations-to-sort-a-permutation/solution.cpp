#include <vector>
#include <algorithm>

using namespace std;

class Solution {
public:
    int minOperations(vector<int>& nums) {
        int n = nums.size();
        if (n == 1) {
            return 0;
        }

        // Locate index of 0
        int pos0 = 0;
        for (int i = 0; i < n; ++i) {
            if (nums[i] == 0) {
                pos0 = i;
                break;
            }
        }

        // Check if nums is a cyclic shift of [0, 1, ..., n - 1]
        bool isForward = true;
        for (int i = 0; i < n; ++i) {
            if (nums[(pos0 + i) % n] != i) {
                isForward = false;
                break;
            }
        }

        // Check if nums is a cyclic shift of [n - 1, ..., 1, 0]
        bool isReverse = true;
        for (int i = 0; i < n; ++i) {
            if (nums[(pos0 - i + n) % n] != i) {
                isReverse = false;
                break;
            }
        }

        if (!isForward && !isReverse) {
            return -1;
        }

        int ans = n + 5;
        if (isForward) {
            // Option A: pos0 left rotations
            // Option B: Reverse + (n - pos0) left rotations + Reverse
            ans = min(ans, min(pos0, n - pos0 + 2));
        }
        if (isReverse) {
            // Option A: Move 0 to index (n - 1) via left rotations, then Reverse
            // Option B: Reverse (0 moves to n - 1 - pos0), then left rotations to index 0
            int move0ToEnd = (pos0 + 1) % n;
            ans = min(ans, min(move0ToEnd + 1, n - pos0));
        }

        return ans;
    }
};
