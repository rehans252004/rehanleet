#include <vector>
#include <string>
#include <unordered_map>

using namespace std;

class Solution {
public:
    vector<string> findRepeatedDnaSequences(string s) {
        vector<string> ans;
        if (s.length() <= 10) {
            return ans;
        }

        unordered_map<string, int> counts;
        for (int i = 0; i <= (int)s.length() - 10; ++i) {
            string sub = s.substr(i, 10);
            if (++counts[sub] == 2) {
                ans.push_back(sub);
            }
        }

        return ans;
    }
};
