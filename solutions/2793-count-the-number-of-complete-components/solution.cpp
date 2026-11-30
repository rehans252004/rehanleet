class Solution {
private:
    void dfs(int node, const vector<vector<int>>& adj, vector<bool>& visited, int& vertexCount, int& degreeSum) {
        visited[node] = true;
        vertexCount++;
        degreeSum += adj[node].size();

        for (int neighbor : adj[node]) {
            if (!visited[neighbor]) {
                dfs(neighbor, adj, visited, vertexCount, degreeSum);
            }
        }
    }

public:
    int countCompleteComponents(int n, vector<vector<int>>& edges) {
        vector<vector<int>> adj(n);
        for (const auto& edge : edges) {
            adj[edge[0]].push_back(edge[1]);
            adj[edge[1]].push_back(edge[0]);
        }

        vector<bool> visited(n, false);
        int completeCount = 0;

        for (int i = 0; i < n; i++) {
            if (!visited[i]) {
                int vertexCount = 0;
                int degreeSum = 0;
                dfs(i, adj, visited, vertexCount, degreeSum);

                if (degreeSum == vertexCount * (vertexCount - 1)) {
                    completeCount++;
                }
            }
        }

        return completeCount;
    }
};
