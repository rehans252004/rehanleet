#include <vector>
#include <algorithm>

class Solution {
public:
    bool uniformArray(std::vector<int>& nums1) {
        int min_val = *std::min_element(nums1.begin(), nums1.end());
        
        if (min_val % 2 == 1) {
            return true;
        }
        
        for (int x : nums1) {
            if (x % 2 == 1) {
                return false;
            }
        }
        
        return true;
    }
};
