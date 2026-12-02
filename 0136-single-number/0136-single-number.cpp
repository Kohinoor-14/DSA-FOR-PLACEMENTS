class Solution {
public:
    int singleNumber(vector<int>& nums) {
        int n = nums.size();
        unordered_map<int, int> count;
        for(int i=0; i<n;i++) {
            count[nums[i]]++;
        }
        for(int i=0; i<n; i++) {
            if(count[nums[i]] == 1) {
                return nums[i];
            }
        }
        return -1;
        
    }
};