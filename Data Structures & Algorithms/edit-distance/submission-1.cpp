class Solution {
public:
    int minDistance(string word1, string word2) {
        int n = word1.size();
        int m = word2.size();

        vector<vector<int>> dp(
            n + 1, vector<int>(m + 1, 0)
        );

        // Base cases
        for (int i = 0; i <= n; i++) {
            dp[i][0] = i;
        }

        for (int j = 0; j <= m; j++) {
            dp[0][j] = j;
        }

        // Fill the DP table
        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= m; j++) {

                if (word1[i - 1] == word2[j - 1]) {
                    dp[i][j] = dp[i-1][j-1];
                } 
                else {
                    dp[i][j] = 1 + min(
                        dp[i-1][j],
                        min(dp[i-1][j-1], dp[i][j-1])
                    );
                }
            }
        }

        return dp[n][m];
    }
};


/*
PROBLEM: Edit Distance

Given two strings word1 and word2, find the minimum number
of operations required to convert word1 into word2.

Allowed operations:
1. Insert a character.
2. Delete a character.
3. Replace a character.

APPROACH: 2D Dynamic Programming

STATE:
dp[i][j] = Minimum operations required to convert the first
           i characters of word1 into the first j characters
           of word2.

BASE CASES:
- dp[i][0] = i
  Converting a string of length i into an empty string
  requires i deletions.

- dp[0][j] = j
  Converting an empty string into a string of length j
  requires j insertions.

TRANSITIONS:

1. If the current characters match:
   word1[i-1] == word2[j-1]

   No operation is required.
   dp[i][j] = dp[i-1][j-1]

2. If the characters don't match, consider three operations:

   INSERT:
   dp[i][j-1] + 1

   DELETE:
   dp[i-1][j] + 1

   REPLACE:
   dp[i-1][j-1] + 1

   Choose the operation with minimum cost:

   dp[i][j] = 1 + min(
       dp[i][j-1],
       dp[i-1][j],
       dp[i-1][j-1]
   )

FINAL ANSWER:
dp[n][m]

INTUITION:
At every position, compare the last characters of the
two prefixes.

If they match, carry forward the diagonal answer.
Otherwise, try all three possible operations and choose
the one resulting in minimum total operations.

The DP table builds solutions for smaller prefixes and
uses them to solve larger prefixes.

COMPLEXITY:
Time:  O(n * m) - Every DP state is calculated once.
Space: O(n * m) - 2D DP table.
*/

