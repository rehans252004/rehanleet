#include <vector>
#include <queue>
#include <tuple>
#include <algorithm>

using namespace std;

class Solution {
public:
    int maximumSafenessFactor(vector<vector<int>>& grid) {
        int n = grid.size();
        if (grid[0][0] == 1 || grid[n - 1][n - 1] == 1) {
            return 0;
        }

        // Step 1: Multi-source BFS from all thieves to compute Manhattan distances
        vector<vector<int>> dist(n, vector<int>(n, -1));
        queue<pair<int, int>> q;

        for (int r = 0; r < n; ++r) {
            for (int c = 0; c < n; ++c) {
                if (grid[r][c] == 1) {
                    dist[r][c] = 0;
                    q.push({r, c});
                }
            }
        }

        const int dirs[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
        while (!q.empty()) {
            auto [r, c] = q.front();
            q.pop();

            for (const auto& d : dirs) {
                int nr = r + d[0];
                int nc = c + d[1];
                if (nr >= 0 && nr < n && nc >= 0 && nc < n && dist[nr][nc] == -1) {
                    dist[nr][nc] = dist[r][c] + 1;
                    q.push({nr, nc});
                }
            }
        }

        // Step 2: Modified Dijkstra (Max-Heap) to maximize the minimum safeness factor
        priority_queue<tuple<int, int, int>> pq;
        pq.push({dist[0][0], 0, 0});
        dist[0][0] = -1; // Mark (0, 0) as visited

        while (!pq.empty()) {
            auto [safe, r, c] = pq.top();
            pq.pop();

            if (r == n - 1 && c == n - 1) {
                return safe;
            }

            for (const auto& d : dirs) {
                int nr = r + d[0];
                int nc = c + d[1];
                if (nr >= 0 && nr < n && nc >= 0 && nc < n && dist[nr][nc] != -1) {
                    pq.push({min(safe, dist[nr][nc]), nr, nc});
                    dist[nr][nc] = -1; // Mark visited upon pushing to avoid duplicate work
                }
            }
        }

        return 0;
    }
};
