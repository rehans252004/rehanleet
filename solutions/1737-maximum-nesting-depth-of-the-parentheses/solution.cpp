class Solution {
public:
    int maxDepth(string s) {
        int currentDepth = 0;
        int maxDepthFound = 0;

        for (char c : s) {
            if (c == '(') {
                currentDepth++;
                maxDepthFound = max(maxDepthFound, currentDepth);
            } else if (c == ')') {
                currentDepth--;
            }
        }

        return maxDepthFound;
    }
};
