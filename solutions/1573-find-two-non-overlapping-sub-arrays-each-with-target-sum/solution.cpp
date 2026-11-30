class Solution {
public:
    int minSumOfLengths(vector<int>& arr, int target) {
        int n = arr.size();
        const int INF = 1e9;
        
        // minLen[i] = minimum length of a subarray with sum == target ending at or before index i
        vector<int> minLen(n, INF);
        
        int left = 0;
        int currentSum = 0;
        int ans = INF;

        for (int right = 0; right < n; right++) {
            currentSum += arr[right];

            while (currentSum > target) {
                currentSum -= arr[left];
                left++;
            }

            if (currentSum == target) {
                int currLen = right - left + 1;
                if (left > 0 && minLen[left - 1] != INF) {
                    ans = min(ans, currLen + minLen[left - 1]);
                }
                minLen[right] = (right > 0) ? min(minLen[right - 1], currLen) : currLen;
            } else {
                minLen[right] = (right > 0) ? minLen[right - 1] : INF;
            }
        }

        return (ans == INF) ? -1 : ans;
    }
};
