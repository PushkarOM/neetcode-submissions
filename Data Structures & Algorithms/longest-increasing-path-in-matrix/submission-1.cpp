class Solution {
public:
    int dfs(int i, int j,
            vector<vector<int>>& matrix,
            vector<vector<int>>& dp) {

        if (dp[i][j] != 0)
            return dp[i][j];

        dp[i][j] = 1;

        int dx[] = {-1, 1, 0, 0};
        int dy[] = {0, 0, -1, 1};

        int m = matrix.size();
        int n = matrix[0].size();

        for (int d = 0; d < 4; d++) {
            int ni = i + dx[d];
            int nj = j + dy[d];

            if (ni >= 0 && ni < m &&
                nj >= 0 && nj < n &&
                matrix[ni][nj] > matrix[i][j]) {

                dp[i][j] = max(
                    dp[i][j],
                    1 + dfs(ni, nj, matrix, dp)
                );
            }
        }

        return dp[i][j];
    }

    int longestIncreasingPath(vector<vector<int>>& matrix) {
        int m = matrix.size();
        int n = matrix[0].size();

        vector<vector<int>> dp(m, vector<int>(n, 0));

        int ans = 0;

        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                ans = max(ans, dfs(i, j, matrix, dp));
            }
        }

        return ans;
    }
};


/*
PROBLEM: Longest Increasing Path in a Matrix

Given an m x n integer matrix, find the length of the
longest strictly increasing path.

Movement is allowed only in 4 directions:
UP, DOWN, LEFT, RIGHT.
Diagonal movement is not allowed.

APPROACH: DFS + DP (Memoization)

CORE INTUITION:
- Treat every cell as a starting point.
- From a cell, we can only move to an adjacent cell
  having a strictly greater value.
- Find the longest increasing path starting from each cell.
- The maximum among all starting cells is our answer.

DP STATE:
dp[i][j] = Length of the longest increasing path
           STARTING from cell (i, j).

TRANSITION:
For every valid neighbor (ni, nj):

If matrix[ni][nj] > matrix[i][j]:

    dp[i][j] = max(dp[i][j],
                   1 + dfs(ni, nj))

Initialize dp[i][j] = 1 because the current cell
itself contributes one to the path.

MEMOIZATION:
- Initially, all dp values are 0.
- If dp[i][j] != 0, the result is already calculated.
- Return the stored result instead of exploring again.

WHY NO VISITED ARRAY?
Every move must go to a strictly greater value.
Therefore, we can never revisit a previous cell
in the same path. Cycles are impossible.

FINAL ANSWER:
Run DFS from every cell and maintain:

    ans = max(ans, dfs(i, j))

COMPLEXITY:
- Time: O(m * n)
  Every cell is calculated once, checking at most
  four neighbors.

- Space: O(m * n)
  DP matrix + recursion stack.

KEY LEARNING:
When a grid problem asks for the longest path and
movement follows a strict ordering condition,
think of DFS + Memoization.

The strict ordering creates a DAG implicitly,
allowing us to apply DP on top of DFS.
*/
