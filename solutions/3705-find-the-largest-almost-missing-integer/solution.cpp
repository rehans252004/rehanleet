class Solution {
public:
    int largestInteger(vector<int>& nums, int k) {
        int n = nums.size();
        int subarrayCount[51] = {0};

        for (int i = 0; i <= n - k; i++) {
            bool seen[51] = {false};
            for (int j = i; j < i + k; j++) {
                if (!seen[nums[j]]) {
                    seen[nums[j]] = true;
                    subarrayCount[nums[j]]++;
                }
            }
        }

        for (int val = 50; val >= 0; val--) {
            if (subarrayCount[val] == 1) {
                return val;
            }
        }

        return -1;
    }
};
