class Solution {
public:
    int longestSubsequence(vector<int>& nums) {
        int totalXor = 0;
        bool hasNonZero = false;

        for (int num : nums) {
            totalXor ^= num;
            if (num != 0) {
                hasNonZero = true;
            }
        }

        if (totalXor != 0) {
            return static_cast<int>(nums.size());
        }
        return hasNonZero ? static_cast<int>(nums.size()) - 1 : 0;
    }
};
