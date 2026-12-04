class Solution {
public:
    int findTargetSumWays(vector<int>& nums, int target) {

        int n = nums.size();
        int offset = accumulate(nums.begin(), nums.end(), 0);

        if(abs(target) > offset) return 0;

        vector<vector<int>> dp(
            n + 1,
            vector<int>(2 * offset + 1, 0)
        );

        dp[0][offset] = 1;

        for(int i = 1; i <= n; i++){
            for(int j = 0; j <= 2 * offset; j++){

                int left = j - nums[i-1];
                int right = j + nums[i-1];

                if(left >= 0)
                    dp[i][j] += dp[i-1][left];

                if(right <= 2 * offset)
                    dp[i][j] += dp[i-1][right];

            }
        }

        return dp[n][target + offset];
    }
};