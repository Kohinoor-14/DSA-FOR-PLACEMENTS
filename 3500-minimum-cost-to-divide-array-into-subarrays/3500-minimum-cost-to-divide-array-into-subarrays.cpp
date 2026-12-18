
class Solution {
public:
    long long minimumCost(vector<int>& nums, vector<int>& cost, int k) {
        int n = nums.size();

        vector<long long> prefNum(n + 1, 0);
        vector<long long> prefCost(n + 1, 0);

        // Calculate prefix sums
        for (int i = 0; i < n; i++) {
            prefNum[i + 1] = prefNum[i] + nums[i];
            prefCost[i + 1] = prefCost[i] + cost[i];
        }

        // dp[i] = minimum cost to divide first i elements
        vector<long long> dp(n + 1, LLONG_MAX);

        dp[0] = 0;

        for (int i = 1; i <= n; i++) {
            for (int j = 0; j < i; j++) {

                long long current =
                    dp[j]
                    + prefNum[i] * (prefCost[i] - prefCost[j])
                    + 1LL * k * (prefCost[n] - prefCost[j]);

                dp[i] = min(dp[i], current);
            }
        }

        return dp[n];
    }
};
