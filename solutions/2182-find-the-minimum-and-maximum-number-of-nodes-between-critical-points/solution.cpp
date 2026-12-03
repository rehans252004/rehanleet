class Solution {
public:
    vector<int> nodesBetweenCriticalPoints(ListNode* head) {
        int firstIdx = -1;
        int prevIdx = -1;
        int minDist = INT_MAX;

        ListNode* prev = head;
        ListNode* curr = head->next;
        int idx = 1;

        while (curr && curr->next) {
            bool isMax = (curr->val > prev->val && curr->val > curr->next->val);
            bool isMin = (curr->val < prev->val && curr->val < curr->next->val);

            if (isMax || isMin) {
                if (firstIdx == -1) {
                    firstIdx = idx;
                } else {
                    minDist = min(minDist, idx - prevIdx);
                }
                prevIdx = idx;
            }

            prev = curr;
            curr = curr->next;
            idx++;
        }

        if (firstIdx == -1 || firstIdx == prevIdx) {
            return {-1, -1};
        }

        return {minDist, prevIdx - firstIdx};
    }
};
