#include <vector>
#include <queue>
#include <algorithm>
#include <climits>

using namespace std;

class Solution {
public:
    int findMaxPathScore(vector<vector<int>>& edges, vector<bool>& online, long long k) {
        int n = online.size();
        vector<vector<pair<int, int>>> adj(n);
        vector<int> indegree(n, 0);
        vector<int> weights;
        weights.reserve(edges.size());

        // 1. Build graph using only online nodes
        for (const auto& e : edges) {
            int u = e[0], v = e[1], cost = e[2];
            if (online[u] && online[v]) {
                adj[u].push_back({v, cost});
                ++indegree[v];
                weights.push_back(cost);
            }
        }

        if (weights.empty()) {
            return -1;
        }

        // 2. Compute Topological Order once (Kahn's Algorithm)
        queue<int> q;
        for (int i = 0; i < n; ++i) {
            if (indegree[i] == 0) {
                q.push(i);
            }
        }

        vector<int> topo;
        topo.reserve(n);
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            topo.push_back(u);
            for (const auto& [v, cost] : adj[u]) {
                if (--indegree[v] == 0) {
                    q.push(v);
                }
            }
        }

        // Sort and deduplicate candidate edge weights for binary search
        sort(weights.begin(), weights.end());
        weights.erase(unique(weights.begin(), weights.end()), weights.end());

        const long long INF = k + 1;
        vector<long long> dist(n);

        // Helper: minimum total cost from 0 to n-1 using only edges with cost >= minEdgeCost
        auto canReach = [&](int minEdgeCost) -> bool {
            fill(dist.begin(), dist.end(), INF);
            dist[0] = 0;

            for (int u : topo) {
                if (dist[u] > k) continue;
                for (const auto& [v, cost] : adj[u]) {
                    if (cost >= minEdgeCost && dist[u] + cost < dist[v]) {
                        dist[v] = dist[u] + cost;
                    }
                }
            }
            return dist[n - 1] <= k;
        };

        // 3. Binary search on the sorted unique edge weights
        int low = 0, high = (int)weights.size() - 1;
        int ans = -1;

        while (low <= high) {
            int mid = low + (high - low) / 2;
            if (canReach(weights[mid])) {
                ans = weights[mid];
                low = mid + 1;
            } else {
                high = mid - 1;
            }
        }

        return ans;
    }
};
