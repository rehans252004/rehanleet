#include <vector>
#include <queue>
#include <algorithm>

using namespace std;

class Solution {
public:
    int maximumSafenessFactor(vector<vector<int>>& grid) {
        int n = grid.size();
        if (grid[0][0] == 1 || grid[n - 1][n - 1] == 1) {
            return 0;
        }

        // Step 1: Multi-source BFS from all thieves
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

        // Helper: check if a path exists using only cells with dist >= minSafe
        auto canReach = [&](int minSafe) -> bool {
            if (dist[0][0] < minSafe || dist[n - 1][n - 1] < minSafe) {
                return false;
            }

            vector<vector<bool>> vis(n, vector<bool>(n, false));
            queue<pair<int, int>> bfs;
            bfs.push({0, 0});
            vis[0][0] = true;

            while (!bfs.empty()) {
                auto [r, c] = bfs.front();
                bfs.pop();

                if (r == n - 1 && c == n - 1) {
                    return true;
                }

                for (const auto& d : dirs) {
                    int nr = r + d[0];
                    int nc = c + d[1];
                    if (nr >= 0 && nr < n && nc >= 0 && nc < n &&
                        !vis[nr][nc] && dist[nr][nc] >= minSafe) {
                        vis[nr][nc] = true;
                        bfs.push({nr, nc});
                    }
                }
            }
            return false;
        };

        // Step 2: Binary search on the maximum achievable safeness factor
        int low = 0;
        int high = min(dist[0][0], dist[n - 1][n - 1]);
        int ans = 0;

        while (low <= high) {
            int mid = low + (high - low) / 2;
            if (canReach(mid)) {
                ans = mid;
                low = mid + 1;
            } else {
                high = mid - 1;
            }
        }

        return ans;
    }
};
