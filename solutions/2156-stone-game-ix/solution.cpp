class Solution {
public:
    bool stoneGameIX(vector<int>& stones) {
        int count[3] = {0, 0, 0};
        for (int s : stones) {
            count[s % 3]++;
        }

        // If count[0] is even, each 0-stone is paired off without changing turn parity.
        // Alice wins iff both remainder-1 and remainder-2 stones exist so she can avoid 0 mod 3.
        if (count[0] % 2 == 0) {
            return count[1] >= 1 && count[2] >= 1;
        }

        // If count[0] is odd, turn parity flips, allowing Bob to win by running out the stones
        // unless one non-zero bucket exceeds the other by more than 2.
        return abs(count[1] - count[2]) > 2;
    }
};
