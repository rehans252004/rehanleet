#include <string>
#include <vector>

using namespace std;

class Solution {
public:
    string intToRoman(int num) {
        const vector<pair<int, string>> roman = {
            {1000, "M"}, {900, "CM"}, {500, "D"}, {400, "CD"},
            {100,  "C"}, {90,  "XC"}, {50,  "L"}, {40,  "XL"},
            {10,   "X"}, {9,   "IX"}, {5,   "V"}, {4,   "IV"},
            {1,    "I"}
        };

        string ans;
        for (const auto& [val, sym] : roman) {
            if (num == 0) break;
            while (num >= val) {
                ans += sym;
                num -= val;
            }
        }

        return ans;
    }
};
