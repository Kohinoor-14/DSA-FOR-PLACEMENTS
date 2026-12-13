class Solution {
public:
    int lengthOfLongestSubstring(string s) {
        int n = s.size();
        unordered_map<char, int> count;
        int left = 0;
        int maxlen = 0;
        for(int i=0; i<n; i++) {
            count[s[i]]++;

            while(count[s[i]] > 1) {
            count[s[left]]--;
            left++;
            }
            maxlen = max(maxlen, i - left +1);
       }
       return maxlen;
        
    }
};