class Solution {
public:
    bool isInterleave(string s1, string s2, string s3) {
        int n = s1.size();
        int m = s2.size();

        if (n + m != s3.size()) return false;

        vector<vector<bool>> dp(n + 1, vector<bool>(m + 1, false));
        dp[0][0] = true;

        for(int i = 0; i <= n; i++){
            for(int j = 0; j <= m; j++){
                if(i > 0){
                    dp[i][j] = (dp[i-1][j] && s1[i-1] == s3[i+j-1]);
                }

                if(j > 0){
                    dp[i][j] = dp[i][j] ||
                           (dp[i][j-1] && s2[j-1] == s3[i+j-1]);
                }
                
            }
        }

        return dp[n][m];
    } 
};

/*
Problem: Interleaving String

Given strings s1, s2 and s3, determine whether s3 can be formed
by interleaving s1 and s2.

Interleaving means:
- Every character of s1 and s2 must be used exactly once.
- The relative order of characters in each original string
  must be preserved.
- Characters can be taken in consecutive chunks from either string.
- We do not have to alternate one character at a time.

Example:
s1 = "aaaa"
s2 = "bbbb"
s3 = "aabbbbaa"

We can take "aa" from s1, "bbbb" from s2, and "aa" from s1.
Hence, s3 is a valid interleaving.


Approach: Dynamic Programming (2D DP)

Observation:
At every position in s3, we can choose to take the next
character from either s1 or s2.

We need to explore whether at least one sequence of choices
can successfully form s3.

DP State:
dp[i][j] = true if the first i characters of s1 and the first
j characters of s2 can form the first i+j characters of s3.

The next character of s3 to match is at index i+j-1
when calculating dp[i][j].


Base Case:
dp[0][0] = true

Both strings are empty, so they can form an empty s3.

All other states are initially false.


Transition:

Option 1: Take the next character from s1.

If dp[i-1][j] is true and s1[i-1] matches s3[i+j-1],
then dp[i][j] can be true.

Option 2: Take the next character from s2.

If dp[i][j-1] is true and s2[j-1] matches s3[i+j-1],
then dp[i][j] can be true.

Therefore:

dp[i][j] =
    (dp[i-1][j] && s1[i-1] == s3[i+j-1])
    ||
    (dp[i][j-1] && s2[j-1] == s3[i+j-1])

Boundary Handling:
- Start loops from i = 0 and j = 0.
- Check i > 0 before accessing s1[i-1].
- Check j > 0 before accessing s2[j-1].
- This automatically calculates the first row and column,
  where characters are taken from only one string.

Length Check:
If s1.length() + s2.length() != s3.length(),
return false immediately.

Final Answer:
dp[n][m]

This represents using all characters of both s1 and s2
to form the entire s3.


Complexity:
Time:  O(n * m)
Space: O(n * m)

Each DP state is calculated once, using constant-time
transitions.
*/
