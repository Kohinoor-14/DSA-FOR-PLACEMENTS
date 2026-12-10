#include <vector>
#include <unordered_map>
using namespace std;

class Solution {
public:
    vector<int> arrayChange(vector<int>& nums, vector<vector<int>>& operations) {
        unordered_map<int, int> pos;
        
        // Map each value to its current index
        for (int i = 0; i < nums.size(); ++i) {
            pos[nums[i]] = i;
        }
        
        // Apply each operation in O(1) time
        for (const auto& op : operations) {
            int oldVal = op[0];
            int newVal = op[1];
            
            int idx = pos[oldVal];
            nums[idx] = newVal;
            
            // Update the index mapping
            pos.erase(oldVal);
            pos[newVal] = idx;
        }
        
        return nums;
    }
};
