class Solution {
private:
    int n;
    vector<vector<int>> adj;
    vector<int> tin, tout, depth;
    vector<vector<int>> up;
    vector<int> bit;
    int timer = 0;
    const int LOG = 17;

    void dfs(int u, int p, int d) {
        tin[u] = ++timer;
        depth[u] = d;
        up[u][0] = p;
        for (int j = 1; j < LOG; j++) {
            up[u][j] = up[up[u][j - 1]][j - 1];
        }
        for (int v : adj[u]) {
            if (v != p) {
                dfs(v, u, d + 1);
            }
        }
        tout[u] = timer;
    }

    int getLCA(int u, int v) {
        if (depth[u] < depth[v]) swap(u, v);
        int diff = depth[u] - depth[v];
        for (int j = 0; j < LOG; j++) {
            if ((diff >> j) & 1) {
                u = up[u][j];
            }
        }
        if (u == v) return u;
        for (int j = LOG - 1; j >= 0; j--) {
            if (up[u][j] != up[v][j]) {
                u = up[u][j];
                v = up[v][j];
            }
        }
        return up[u][0];
    }

    void add(int idx, int val) {
        for (; idx <= n; idx += idx & -idx) {
            bit[idx] ^= val;
        }
    }

    void rangeXor(int l, int r, int val) {
        add(l, val);
        if (r + 1 <= n) {
            add(r + 1, val);
        }
    }

    int pointQuery(int idx) {
        int res = 0;
        for (; idx > 0; idx -= idx & -idx) {
            res ^= bit[idx];
        }
        return res;
    }

public:
    vector<bool> palindromePath(int n, vector<vector<int>>& edges, string s, vector<string>& queries) {
        this->n = n;
        adj.assign(n, {});
        for (const auto& e : edges) {
            adj[e[0]].push_back(e[1]);
            adj[e[1]].push_back(e[0]);
        }

        tin.resize(n);
        tout.resize(n);
        depth.resize(n);
        up.assign(n, vector<int>(LOG, 0));
        bit.assign(n + 2, 0);

        dfs(0, 0, 0);

        vector<int> nodeMask(n);
        for (int i = 0; i < n; i++) {
            nodeMask[i] = 1 << (s[i] - 'a');
            rangeXor(tin[i], tout[i], nodeMask[i]);
        }

        vector<bool> answer;
        for (const string& q : queries) {
            if (q[0] == 'u') {
                // Parse "update u c"
                int space1 = 6;
                int space2 = q.find(' ', space1 + 1);
                int u = stoi(q.substr(space1 + 1, space2 - space1 - 1));
                char c = q[space2 + 1];

                int newMask = 1 << (c - 'a');
                int diffMask = nodeMask[u] ^ newMask;
                if (diffMask != 0) {
                    rangeXor(tin[u], tout[u], diffMask);
                    nodeMask[u] = newMask;
                }
            } else {
                // Parse "query u v"
                int space1 = 5;
                int space2 = q.find(' ', space1 + 1);
                int u = stoi(q.substr(space1 + 1, space2 - space1 - 1));
                int v = stoi(q.substr(space2 + 1));

                int lca = getLCA(u, v);
                int pathMask = pointQuery(tin[u]) ^ pointQuery(tin[v]) ^ nodeMask[lca];
                
                // Valid palindrome iff at most 1 bit is set in pathMask
                answer.push_back((pathMask & (pathMask - 1)) == 0);
            }
        }

        return answer;
    }
};
