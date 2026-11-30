class Solution {
public:
    int minimizeSum(vector<int>& nums) {
        int n = nums.size();
        sort(nums.begin(), nums.end());
        
        // Changing two elements sets the low score to 0 (by matching existing values)
        // and shrinks the high score (max - min) across three cases:
        // 1. Change 2 smallest: nums[n - 1] - nums[2]
        // 2. Change 2 largest:  nums[n - 3] - nums[0]
        // 3. Change 1 of each:  nums[n - 2] - nums[1]
        return min({
            nums[n - 1] - nums[2],
            nums[n - 3] - nums[0],
            nums[n - 2] - nums[1]
        });
    }
};
