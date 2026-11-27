class Solution {
public:
    bool isPalindrome(int x) {
        // Negative numbers and non-zero multiples of 10 are never palindromes
        if (x < 0 || (x % 10 == 0 && x != 0)) {
            return false;
        }

        int revertedHalf = 0;
        while (x > revertedHalf) {
            revertedHalf = revertedHalf * 10 + x % 10;
            x /= 10;
        }

        // Exact match for even length, or drop middle digit for odd length
        return x == revertedHalf || x == revertedHalf / 10;
    }
};

