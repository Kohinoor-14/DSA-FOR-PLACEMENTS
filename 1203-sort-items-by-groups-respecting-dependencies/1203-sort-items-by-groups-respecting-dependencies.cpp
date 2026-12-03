#include <vector>
#include <queue>

using namespace std;

class Solution {
private:
    // Helper function for Kahn's Algorithm (Topological Sort)
    vector<int> topoSort(vector<vector<int>>& adj, vector<int>& indegree) {
        queue<int> q;
        for (int i = 0; i < indegree.size(); i++) {
            if (indegree[i] == 0) {
                q.push(i);
            }
        }

        vector<int> order;
        while (!q.empty()) {
            int curr = q.front();
            q.pop();
            order.push_back(curr);

            for (int next : adj[curr]) {
                indegree[next]--;
                if (indegree[next] == 0) {
                    q.push(next);
                }
            }
        }

        // If we couldn't visit all nodes, there is a cycle
        return order.size() == indegree.size() ? order : vector<int>();
    }

public:
    vector<int> sortItems(int n, int m, vector<int>& group, vector<vector<int>>& beforeItems) {
        // Step 1: Give every ungrouped item (-1) its own unique group ID
        int totalGroups = m;
        for (int i = 0; i < n; i++) {
            if (group[i] == -1) {
                group[i] = totalGroups++;
            }
        }

        // Step 2: Build adjacency lists and indegree arrays for both items and groups
        vector<vector<int>> itemAdj(n);
        vector<int> itemIndegree(n, 0);

        vector<vector<int>> groupAdj(totalGroups);
        vector<int> groupIndegree(totalGroups, 0);

        for (int curr = 0; curr < n; curr++) {
            for (int prev : beforeItems[curr]) {
                // Item dependency: prev must come before curr
                itemAdj[prev].push_back(curr);
                itemIndegree[curr]++;

                // Group dependency: if they belong to different groups, group[prev] must come before group[curr]
                if (group[prev] != group[curr]) {
                    groupAdj[group[prev]].push_back(group[curr]);
                    groupIndegree[group[curr]]++;
                }
            }
        }

        // Step 3: Topologically sort both items and groups
        vector<int> sortedItems = topoSort(itemAdj, itemIndegree);
        vector<int> sortedGroups = topoSort(groupAdj, groupIndegree);

        // If either has a cycle, no valid ordering exists
        if (sortedItems.empty() || sortedGroups.empty()) {
            return {};
        }

        // Step 4: Group the sorted items into their respective group buckets
        vector<vector<int>> groupedItems(totalGroups);
        for (int item : sortedItems) {
            groupedItems[group[item]].push_back(item);
        }

        // Step 5: Assemble the final answer following the sorted group order
        vector<int> result;
        for (int grp : sortedGroups) {
            for (int item : groupedItems[grp]) {
                result.push_back(item);
            }
        }

        return result;
    }
};
