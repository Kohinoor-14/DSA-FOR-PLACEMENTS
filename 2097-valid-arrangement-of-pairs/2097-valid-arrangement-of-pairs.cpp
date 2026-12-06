#include <vector>
#include <unordered_map>
#include <stack>
#include <algorithm>

using namespace std;

class Solution {
public:
    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {
        unordered_map<int, vector<int>> adj;
        unordered_map<int, int> inDegree, outDegree;

        // 1. Build the directed graph and track degrees
        for (const auto& pair : pairs) {
            int u = pair[0], v = pair[1];
            adj[u].push_back(v);
            outDegree[u]++;
            inDegree[v]++;
        }

        // 2. Find the starting node for the Eulerian path
        // If a node has outDegree - inDegree == 1, it must be the start node.
        // Otherwise, it's an Eulerian circuit, so any node with outgoing edges works.
        int startNode = pairs[0][0];
        for (const auto& [node, out] : outDegree) {
            if (out - inDegree[node] == 1) {
                startNode = node;
                break;
            }
        }

        // 3. Hierholzer's Algorithm (Iterative DFS to avoid recursion stack overflow)
        vector<vector<int>> result;
        stack<int> st;
        st.push(startNode);

        while (!st.empty()) {
            int curr = st.top();
            if (!adj[curr].empty()) {
                int nextNode = adj[curr].back();
                adj[curr].pop_back(); // Remove visited edge
                st.push(nextNode);
            } else {
                st.pop();
                if (!st.empty()) {
                    result.push_back({st.top(), curr});
                }
            }
        }

        // 4. Edges were added in reverse order during backtracking
        reverse(result.begin(), result.end());
        return result;
    }
};
