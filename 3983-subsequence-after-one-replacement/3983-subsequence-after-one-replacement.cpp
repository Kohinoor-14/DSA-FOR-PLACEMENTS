
class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        int n = s.size();
        int m = t.size();

        const int INF = m + 1;

        // prefix[i] = position just after matching
        // the first i characters of s
        vector<int> prefix(n + 1, INF);

        prefix[0] = 0;

        int j = 0;

        for (int i = 0; i < n; i++) {
            while (j < m && s[i] != t[j]) {
                j++;
            }

            if (j < m) {
                prefix[i + 1] = j + 1;
                j++;
            }
        }

        // Already a subsequence
        if (prefix[n] != INF) {
            return true;
        }

        // suffix[i] = position where matching
        // of s[i...n-1] can start
        vector<int> suffix(n + 1, -1);

        suffix[n] = m;
        j = m - 1;

        for (int i = n - 1; i >= 0; i--) {
            while (j >= 0 && s[i] != t[j]) {
                j--;
            }

            if (j >= 0) {
                suffix[i] = j;
                j--;
            }
        }

        // Try replacing each character
        for (int i = 0; i < n; i++) {

            if (prefix[i] != INF &&
                suffix[i + 1] != -1 &&
                prefix[i] < suffix[i + 1]) {

                return true;
            }
        }

        return false;
    }
};
