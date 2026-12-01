class Solution {
private:
    struct State {
        int r, c, mask, energy, steps;
    };

public:
    int minMoves(vector<string>& classroom, int energy) {
        int m = classroom.size();
        int n = classroom[0].size();

        int startR = -1, startC = -1;
        int litterId[20][20];
        memset(litterId, -1, sizeof(litterId));
        int totalLitter = 0;

        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (classroom[i][j] == 'S') {
                    startR = i;
                    startC = j;
                } else if (classroom[i][j] == 'L') {
                    litterId[i][j] = totalLitter++;
                }
            }
        }

        if (totalLitter == 0) return 0;
        int targetMask = (1 << totalLitter) - 1;

        // maxEnergy[r][c][mask] tracks the highest remaining energy seen at (r, c, mask)
        vector<vector<vector<int>>> maxEnergy(
            m, vector<vector<int>>(n, vector<int>(1 << totalLitter, -1))
        );

        queue<State> q;
        q.push({startR, startC, 0, energy, 0});
        maxEnergy[startR][startC][0] = energy;

        int dirs[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};

        while (!q.empty()) {
            State curr = q.front();
            q.pop();

            if (curr.mask == targetMask) {
                return curr.steps;
            }

            if (curr.energy == 0) {
                continue;
            }

            for (auto& d : dirs) {
                int nr = curr.r + d[0];
                int nc = curr.c + d[1];

                if (nr < 0 || nr >= m || nc < 0 || nc >= n || classroom[nr][nc] == 'X') {
                    continue;
                }

                int nextEnergy = curr.energy - 1;
                int nextMask = curr.mask;

                if (classroom[nr][nc] == 'R') {
                    nextEnergy = energy;
                } else if (classroom[nr][nc] == 'L') {
                    nextMask |= (1 << litterId[nr][nc]);
                }

                if (nextMask == targetMask) {
                    return curr.steps + 1;
                }

                // Prune if we already reached (nr, nc, nextMask) in fewer/equal steps with >= energy
                if (nextEnergy > maxEnergy[nr][nc][nextMask]) {
                    maxEnergy[nr][nc][nextMask] = nextEnergy;
                    q.push({nr, nc, nextMask, nextEnergy, curr.steps + 1});
                }
            }
        }

        return -1;
    }
};
