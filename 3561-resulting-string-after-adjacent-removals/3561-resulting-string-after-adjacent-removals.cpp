#include <string>
#include <stack>
#include <cmath>
#include <algorithm>

using namespace std;

class Solution {
public:
    string resultingString(string s) {
        stack<char> st;
        
        // 1. Process each character one by one
        for (int i = 0; i < s.length(); i++) {
            char current = s[i];
            
            if (!st.empty()) {
                char top = st.top();
                int diff = abs(top - current);
                
                // Check if they are adjacent ('a'-'b') or wrap around ('a'-'z')
                if (diff == 1 || diff == 25) {
                    st.pop(); // Remove the pair
                } else {
                    st.push(current);
                }
            } else {
                st.push(current);
            }
        }
        
        // 2. Build the final string from the remaining stack elements
        string ans = "";
        while (!st.empty()) {
            ans += st.top();
            st.pop();
        }
        
        // 3. Reverse it because a stack pops in reverse order
        reverse(ans.begin(), ans.end());
        
        return ans;
    }
};
