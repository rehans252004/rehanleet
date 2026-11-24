#include <string>
#include <unordered_map>
#include <cstdlib>

using namespace std;

class Solution {
public:
    string fractionToDecimal(int numerator, int denominator) {
        if (numerator == 0) {
            return "0";
        }

        string ans;
        // Determine sign using XOR on negativity checks
        if ((numerator < 0) ^ (denominator < 0)) {
            ans += '-';
        }

        // Cast to long long before abs() to avoid overflow on INT_MIN (-2^31)
        long long num = llabs((long long)numerator);
        long long den = llabs((long long)denominator);

        // Append integer part
        ans += to_string(num / den);
        long long rem = num % den;
        if (rem == 0) {
            return ans;
        }

        // Append fractional part
        ans += '.';
        unordered_map<long long, int> seen;

        while (rem != 0) {
            if (seen.count(rem)) {
                ans.insert(seen[rem], "(");
                ans += ')';
                break;
            }

            seen[rem] = ans.size();
            rem *= 10;
            ans += to_string(rem / den);
            rem %= den;
        }

        return ans;
    }
};
