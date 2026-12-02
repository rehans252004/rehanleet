#include <vector>
#include <string>
#include <algorithm>
#include <bit>

using namespace std;

class Solution {
public:
    vector<int> maxActiveSectionsAfterTrade(string s, vector<vector<int>>& queries) {
        int n = s.size();
        int total_ones = 0;
        
        // 1. Extract all contiguous '0'-blocks: {start, end, length}
        vector<int> starts, ends, lengths;
        for (int i = 0; i < n; ) {
            if (s[i] == '0') {
                int j = i;
                while (j < n && s[j] == '0') {
                    j++;
                }
                starts.push_back(i);
                ends.push_back(j - 1);
                lengths.push_back(j - i);
                i = j;
            } else {
                total_ones++;
                i++;
            }
        }
        
        int m = starts.size();
        if (m < 2) {
            return vector<int>(queries.size(), total_ones);
        }
        
        // 2. Precompute adjacent pair sums & build Sparse Table for RMQ
        int num_pairs = m - 1;
        int LOG = 32 - __builtin_clz(num_pairs);
        vector<vector<int>> st(LOG, vector<int>(num_pairs));
        
        for (int k = 0; k < num_pairs; k++) {
            st[0][k] = lengths[k] + lengths[k + 1];
        }
        
        for (int j = 1; j < LOG; j++) {
            int step = 1 << (j - 1);
            int limit = num_pairs - (1 << j) + 1;
            for (int idx = 0; idx < limit; idx++) {
                st[j][idx] = max(st[j - 1][idx], st[j - 1][idx + step]);
            }
        }
        
        auto query_rmq = [&](int L, int R) -> int {
            if (L > R) return 0;
            int k = 31 - __builtin_clz(R - L + 1);
            return max(st[k][L], st[k][R - (1 << k) + 1]);
        };
        
        auto eff_len = [&](int idx, int l, int r) -> int {
            return min(ends[idx], r) - max(starts[idx], l) + 1;
        };
        
        // 3. Process queries in O(log m) per query
        vector<int> ans;
        ans.reserve(queries.size());
        
        for (const auto& q : queries) {
            int l = q[0], r = q[1];
            
            // First '0'-block with ends[a] >= l
            int a = lower_bound(ends.begin(), ends.end(), l) - ends.begin();
            // Last '0'-block with starts[b] <= r
            int b = (upper_bound(starts.begin(), starts.end(), r) - starts.begin()) - 1;
            
            if (a >= b) {
                ans.push_back(total_ones);
                continue;
            }
            
            // Candidate 1: Leftmost pair (a, a + 1)
            int best_gain = eff_len(a, l, r) + eff_len(a + 1, l, r);
            
            // Candidate 2: Rightmost pair (b - 1, b)
            if (b - 1 > a) {
                best_gain = max(best_gain, eff_len(b - 1, l, r) + eff_len(b, l, r));
            }
            
            // Candidate 3: Any strictly interior unclipped pair in [a + 1, b - 2]
            if (a + 1 <= b - 2) {
                best_gain = max(best_gain, query_rmq(a + 1, b - 2));
            }
            
            ans.push_back(total_ones + best_gain);
        }
        
        return ans;
    }
};
