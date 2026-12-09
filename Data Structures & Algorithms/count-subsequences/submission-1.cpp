class Solution {
public:
    int numDistinct(string s, string t) {
        int n = s.size(), m = t.size();

        // dp table
        vector<vector<long long>> dp(n + 1, vector<long long>(m + 1,0));

        for(int i = 0; i < n+1; i++) dp[i][0] = 1; // first column to 1

        for(int i = 1; i < n + 1; i++){
            for(int j = 1; j < m + 1; j++){

                if(t[j-1] == s[i-1]){
                    dp[i][j] = dp[i-1][j] + dp[i-1][j-1];
                }
                else{
                    dp[i][j] = dp[i-1][j];
                }
            }
        }

        return dp[n][m];
    }
};

/*
DP Intuition:

dp[i][j] represents the number of ways to form the first j characters
of string t using the first i characters of string s.

For every character in s, we have two choices:

1. Skip the current character:
   dp[i-1][j]

   We move to the previous character of s, but j remains unchanged
   because we still need to form the entire target prefix.

2. Pick the current character:
   Only possible if s[i-1] == t[j-1].

   Since we have matched the current character of t, we only need
   to form the remaining j-1 characters using the previous i-1
   characters of s.

   This gives dp[i-1][j-1].

Transition:
If s[i-1] == t[j-1]:
    dp[i][j] = dp[i-1][j] + dp[i-1][j-1]
Else:
    dp[i][j] = dp[i-1][j]

Base Cases:
- dp[i][0] = 1, since an empty string can always be formed by picking nothing.
- dp[0][j] = 0, since a non-empty string cannot be formed from an empty string.

Final Answer:
dp[n][m], representing the number of ways to form all of t using s.

Time Complexity: O(n * m)
Space Complexity: O(n * m)
*/
