class Solution {
public:
    vector<int> toggleLightBulbs(vector<int>& bulbs) {
        sort(bulbs.begin(), bulbs.end());
        int n = bulbs.size();
        vector<int> ans;
        for(int i=0; i<n;) {
            int count =0; 
            int current = bulbs[i];

            while(i<n && bulbs[i] == current) {
                count ++;
                i++;
            }

            if(count % 2 == 1) {
                ans.push_back(current);
            }
        }
        return ans;
    }
};