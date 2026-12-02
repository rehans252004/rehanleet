class Solution {
private:
    struct DSU {
        vector<int> parent, sz;
        DSU(int n) : parent(n), sz(n, 1) {
            iota(parent.begin(), parent.end(), 0);
        }
        int find(int x) {
            return parent[x] == x ? x : parent[x] = find(parent[x]);
        }
        void unite(int a, int b) {
            a = find(a);
            b = find(b);
            if (a != b) {
                if (sz[a] < sz[b]) swap(a, b);
                parent[b] = a;
                sz[a] += sz[b];
            }
        }
    };

public:
    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = s.size();
        DSU dsu(n);

        for (const auto& p : pairs) {
            dsu.unite(p[0], p[1]);
        }

        // Group indices by connected component root (indices stay in ascending order)
        vector<vector<int>> components(n);
        for (int i = 0; i < n; i++) {
            components[dsu.find(i)].push_back(i);
        }

        for (int root = 0; root < n; root++) {
            if (components[root].size() <= 1) continue;

            string chars;
            chars.reserve(components[root].size());
            for (int idx : components[root]) {
                chars.push_back(s[idx]);
            }

            sort(chars.begin(), chars.end());

            for (size_t k = 0; k < components[root].size(); k++) {
                s[components[root][k]] = chars[k];
            }
        }

        return s;
    }
};
