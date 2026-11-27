#include <vector>
#include <deque>
#include <climits>

using namespace std;

class Solution {
public:
    bool findSafeWalk(vector<vector<int>>& grid, int health) {
        int m = grid.size();
        int n = grid[0].size();

        vector<vector<int>> minDamage(m, vector<int>(n, INT_MAX));
        deque<pair<int, int>> dq;

        minDamage[0][0] = grid[0][0];
        dq.push_front({0, 0});

        const int dirs[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};

        while (!dq.empty()) {
            auto [r, c] = dq.front();
            dq.pop_front();

            // Early exit if damage already consumes all health
            if (minDamage[r][c] >= health) {
                continue;
            }
            if (r == m - 1 && c == n - 1) {
                return true;
            }

            for (const auto& d : dirs) {
                int nr = r + d[0];
                int nc = c + d[1];

                if (nr >= 0 && nr < m && nc >= 0 && nc < n) {
                    int nextDamage = minDamage[r][c] + grid[nr][nc];
                    if (nextDamage < minDamage[nr][nc] && nextDamage < health) {
                        minDamage[nr][nc] = nextDamage;
                        if (grid[nr][nc] == 0) {
                            dq.push_front({nr, nc});
                        } else {
                            dq.push_back({nr, nc});
                        }
                    }
                }
            }
        }

        return minDamage[m - 1][n - 1] < health;
    }
};
