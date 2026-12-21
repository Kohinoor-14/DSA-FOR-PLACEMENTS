class Solution {
public:
    int n, m;
    unordered_map<long long, bool> dp;

    bool solve(int i, int j, int diff, string &s1, string &s2) {

        if (i == n && j == m)
            return diff == 0;

        long long key = ((long long)i * 41 + j) * 40001 + diff + 20000;

        if (dp.count(key))
            return dp[key];

        bool ans = false;

        // Take numbers from s1
        int num = 0;

        for (int k = i; k < n && isdigit(s1[k]); k++) {
            num = num * 10 + (s1[k] - '0');

            if (solve(k + 1, j, diff + num, s1, s2))
                return dp[key] = true;
        }

        // Take numbers from s2
        num = 0;

        for (int k = j; k < m && isdigit(s2[k]); k++) {
            num = num * 10 + (s2[k] - '0');

            if (solve(i, k + 1, diff - num, s1, s2))
                return dp[key] = true;
        }

        // s1 has extra wildcard characters
        // Consume character from s2
        if (diff > 0 && j < m && isalpha(s2[j])) {
            if (solve(i, j + 1, diff - 1, s1, s2))
                return dp[key] = true;
        }

        // s2 has extra wildcard characters
        // Consume character from s1
        if (diff < 0 && i < n && isalpha(s1[i])) {
            if (solve(i + 1, j, diff + 1, s1, s2))
                return dp[key] = true;
        }

        // Both are aligned: match characters
        if (diff == 0 && i < n && j < m &&
            isalpha(s1[i]) && isalpha(s2[j]) &&
            s1[i] == s2[j]) {

            if (solve(i + 1, j + 1, diff, s1, s2))
                return dp[key] = true;
        }

        return dp[key] = false;
    }

    bool possiblyEquals(string s1, string s2) {
        n = s1.size();
        m = s2.size();

        dp.clear();

        return solve(0, 0, 0, s1, s2);
    }
};