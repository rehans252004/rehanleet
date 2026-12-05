class Solution {
public:
    vector<int> arrayRankTransform(vector<int>& arr) {
        vector<int> sortedUnique = arr;
        sort(sortedUnique.begin(), sortedUnique.end());
        sortedUnique.erase(unique(sortedUnique.begin(), sortedUnique.end()), sortedUnique.end());

        vector<int> result;
        result.reserve(arr.size());

        for (int num : arr) {
            int rank = (lower_bound(sortedUnique.begin(), sortedUnique.end(), num) - sortedUnique.begin()) + 1;
            result.push_back(rank);
        }

        return result;
    }
};
