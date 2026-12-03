class Solution {
private:
    // Expands [left, right] to cover all occurrences of every character inside it.
    // Returns -1 if any character inside has its first occurrence before `left`.
    int getValidEnd(const string& s, int left, const vector<int>& first, const vector<int>& last) {
        int right = last[s[left] - 'a'];
        for (int i = left; i <= right; i++) {
            int ch = s[i] - 'a';
            if (first[ch] < left) {
                return -1;
            }
            right = max(right, last[ch]);
        }
        return right;
    }

public:
    vector<string> maxNumOfSubstrings(string s) {
        int n = s.size();
        vector<int> first(26, -1), last(26, -1);

        for (int i = 0; i < n; i++) {
            int ch = s[i] - 'a';
            if (first[ch] == -1) first[ch] = i;
            last[ch] = i;
        }

        // Collect all valid self-contained intervals [left, right]
        vector<pair<int, int>> intervals;
        for (int c = 0; c < 26; c++) {
            if (first[c] == -1) continue;
            int right = getValidEnd(s, first[c], first, last);
            if (right != -1) {
                intervals.push_back({right, first[c]});
            }
        }

        // Sort by right endpoint ascending (classic greedy interval scheduling)
        sort(intervals.begin(), intervals.end());

        vector<string> result;
        int prevEnd = -1;
        for (auto [right, left] : intervals) {
            if (left > prevEnd) {
                result.push_back(s.substr(left, right - left + 1));
                prevEnd = right;
            }
        }

        return result;
    }
};
