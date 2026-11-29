#include <vector>
#include <numeric>

using namespace std;

class Solution {
    struct DSU {
        vector<int> parent;
        vector<int> rank;

        DSU(int n) : parent(n), rank(n, 0) {
            iota(parent.begin(), parent.end(), 0);
        }

        int find(int x) {
            if (parent[x] != x) {
                parent[x] = find(parent[x]);
            }
            return parent[x];
        }

        void unite(int a, int b) {
            int ra = find(a);
            int rb = find(b);
            if (ra == rb) return;
            if (rank[ra] < rank[rb]) swap(ra, rb);
            parent[rb] = ra;
            if (rank[ra] == rank[rb]) ++rank[ra];
        }
    };

public:
    vector<bool> friendRequests(int n, vector<vector<int>>& restrictions, vector<vector<int>>& requests) {
        DSU dsu(n);
        vector<bool> result;
        result.reserve(requests.size());

        for (const auto& req : requests) {
            int rootU = dsu.find(req[0]);
            int rootV = dsu.find(req[1]);

            if (rootU == rootV) {
                result.push_back(true);
                continue;
            }

            bool valid = true;
            for (const auto& res : restrictions) {
                int rootX = dsu.find(res[0]);
                int rootY = dsu.find(res[1]);

                if ((rootX == rootU && rootY == rootV) ||
                    (rootX == rootV && rootY == rootU)) {
                    valid = false;
                    break;
                }
            }

            if (valid) {
                dsu.unite(rootU, rootV);
            }
            result.push_back(valid);
        }

        return result;
    }
};
