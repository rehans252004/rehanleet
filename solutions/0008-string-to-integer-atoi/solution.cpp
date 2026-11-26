#include <string>
#include <climits>
#include <cctype>

using namespace std;

class Solution {
public:
    int myAtoi(string s) {
        int i = 0;
        int n = s.length();

        // 1. Skip leading whitespace
        while (i < n && s[i] == ' ') {
            ++i;
        }

        // 2. Check optional sign
        int sign = 1;
        if (i < n && (s[i] == '-' || s[i] == '+')) {
            if (s[i] == '-') {
                sign = -1;
            }
            ++i;
        }

        // 3. Convert digits and clamp on 32-bit overflow
        int res = 0;
        while (i < n && isdigit(s[i])) {
            int digit = s[i] - '0';

            if (res > INT_MAX / 10 || (res == INT_MAX / 10 && digit > 7)) {
                return (sign == 1) ? INT_MAX : INT_MIN;
            }

            res = res * 10 + digit;
            ++i;
        }

        return sign * res;
    }
};
