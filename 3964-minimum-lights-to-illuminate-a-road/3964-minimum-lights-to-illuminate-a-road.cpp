class Solution {
public:
    int minLights(vector<int>& lights) {
        int n = lights.size();
        vector<int> diff(n + 1, 0);
        for (int i = 0; i < n; ++i) {
            if (lights[i] > 0) {
                int l = max(0, i - lights[i]);
                int r = min(n - 1, i + lights[i]);
                diff[l]++;
                diff[r + 1]--;
            }
        }
        int cur = 0;
        int ans = 0;
        int coveredUntil = -1;
        for (int i = 0; i < n; ++i) {
            cur += diff[i];
            if (cur == 0 && i > coveredUntil) {
                ans++;
                coveredUntil = i + 2;
            }
        }
        return ans;
    }
};