class Solution {
public:
    vector<int> targetIndices(vector<int>& nums, int target) {
        int lessCount = 0;
        int equalCount = 0;

        for (int num : nums) {
            if (num < target) {
                lessCount++;
            } else if (num == target) {
                equalCount++;
            }
        }

        vector<int> result;
        for (int i = 0; i < equalCount; i++) {
            result.push_back(lessCount + i);
        }

        return result;
    }
};
