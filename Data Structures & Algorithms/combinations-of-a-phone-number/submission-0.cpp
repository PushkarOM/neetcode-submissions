class Solution {
public:

    vector<string> mapping = {
        "", "", "abc", "def", "ghi",
        "jkl", "mno", "pqrs", "tuv", "wxyz"
    };

    vector<string> ans;

    void solve(int idx, string &digits, string &curr) {

        // All digits have been processed ( Base Case )
        if(idx == digits.size()) {
            ans.push_back(curr);
            return;
        }

        // Get letters corresponding to current digit
        string letters = mapping[digits[idx] - '0'];

        for(char c : letters) {

            // Choose
            curr.push_back(c);

            // Explore
            solve(idx + 1, digits, curr);

            // Undo
            curr.pop_back();
        }
    }

    vector<string> letterCombinations(string digits) {

        if(digits.empty()) return {};

        string curr = "";
        solve(0, digits, curr);

        return ans;
    }
};