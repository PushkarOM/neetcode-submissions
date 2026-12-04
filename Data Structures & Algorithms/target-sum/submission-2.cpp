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


/*
    Problem: Target Sum (Count the number of expressions)

    INTUITION:
    For every element, we have two choices:
        1. Add the element to the current sum.
        2. Subtract the element from the current sum.

    Instead of generating all 2^n expressions, use DP to count
    how many ways we can reach each possible sum.

    DP STATE:
    dp[i][s + offset] = Number of ways to obtain sum 's'
                        using the first i elements.

    OFFSET:
    Since sums can be negative, shift them into valid array indices.
    offset = sum(nums)

    Actual sum range: [-offset, +offset]
    DP index = actual_sum + offset

    BASE CASE:
    dp[0][offset] = 1

    With zero elements, there is exactly one way to obtain sum 0:
    choose nothing.

    TRANSITION:
    Let x = nums[i-1].

    To obtain current sum s, the previous sum could be:
        1. s - x  (if we added x)
        2. s + x  (if we subtracted x)

    Therefore:
    dp[i][s + offset] =
        dp[i-1][s - x + offset] +
        dp[i-1][s + x + offset]

    Check boundaries before accessing previous states.

    IMPORTANT EDGE CASE:
    If x = 0, both choices lead to the same sum.
    We must add both counts because +0 and -0 are
    two different expressions. Thus, the count doubles.

    FINAL ANSWER:
    dp[n][target + offset]

    COMPLEXITY:
    Time:  O(n * sum(nums))
    Space: O(n * sum(nums))

    KEY TAKEAWAY:
    This is a counting DP. Each state stores the number of
    different ways to reach a particular sum, not just whether
    that sum is possible.
*/
