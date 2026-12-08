#include <vector>
#include <numeric>
#include <cmath>
#include <climits>

using namespace std;

class Solution {
public:
    int minimumAverageDifference(vector<int>& nums) {
        int n = nums.size();
        int ans = 0;
        long long minDiff = LLONG_MAX;
        
        long long prefixSum = 0;
        long long suffixSum = accumulate(nums.begin(), nums.end(), 0LL);

        for (int i = 0; i < n; ++i) {
            prefixSum += nums[i];
            suffixSum -= nums[i];

            long long prefixAvg = prefixSum / (i + 1);
            // Avoid division by zero on the last element
            long long suffixAvg = (i == n - 1) ? 0 : suffixSum / (n - 1 - i);

            long long diff = abs(prefixAvg - suffixAvg);
            if (diff < minDiff) {
                minDiff = diff;
                ans = i;
            }
        }

        return ans;
    }
};
