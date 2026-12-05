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
