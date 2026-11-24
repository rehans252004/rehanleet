class Solution {
public:
    int maxLength(vector<int>& nums) {
        int n = nums.size();
        int ans = 2; // Minimum valid length is always at least 2 (since n >= 2)
        
        // Since 1 <= nums[i] <= 10, max possible lcm is lcm(1..10) = 2520
        // and max possible gcd is 10, so lcm * gcd <= 25200.
        const long long MAX_PROD = 25200;

        for (int i = 0; i < n; ++i) {
            long long prod = 1;
            int g = 0;
            int l = 1;

            for (int j = i; j < n; ++j) {
                prod *= nums[j];
                if (prod > MAX_PROD) {
                    break;
                }

                g = gcd(g, nums[j]);
                l = lcm(l, nums[j]);

                if (prod == 1LL * l * g) {
                    ans = max(ans, j - i + 1);
                }
            }
        }

        return ans;
    }
};
