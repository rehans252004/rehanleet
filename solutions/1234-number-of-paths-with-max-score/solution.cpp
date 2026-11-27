#include <vector>
#include <string>
#include <algorithm>

using namespace std;

class Solution {
public:
    vector<int> pathsWithMaxScore(vector<string>& board) {
        int n = board.size();
        const int MOD = 1e9 + 7;

        vector<vector<int>> maxSum(n, vector<int>(n, -1));
        vector<vector<int>> ways(n, vector<int>(n, 0));

        maxSum[n - 1][n - 1] = 0;
        ways[n - 1][n - 1] = 1;

        const int dirs[3][2] = {{1, 0}, {0, 1}, {1, 1}}; // From down, right, down-right

        for (int r = n - 1; r >= 0; --r) {
            for (int c = n - 1; c >= 0; --c) {
                if ((r == n - 1 && c == n - 1) || board[r][c] == 'X') {
                    continue;
                }

                int bestPrev = -1;
                int totalWays = 0;

                for (const auto& d : dirs) {
                    int nr = r + d[0];
                    int nc = c + d[1];

                    if (nr < n && nc < n && maxSum[nr][nc] != -1) {
                        if (maxSum[nr][nc] > bestPrev) {
                            bestPrev = maxSum[nr][nc];
                            totalWays = ways[nr][nc];
                        } else if (maxSum[nr][nc] == bestPrev) {
                            totalWays = (totalWays + ways[nr][nc]) % MOD;
                        }
                    }
                }

                if (bestPrev != -1) {
                    int val = (board[r][c] == 'E') ? 0 : (board[r][c] - '0');
                    maxSum[r][c] = bestPrev + val;
                    ways[r][c] = totalWays;
                }
            }
        }

        if (maxSum[0][0] == -1) {
            return {0, 0};
        }
        return {maxSum[0][0], ways[0][0]};
    }
};
