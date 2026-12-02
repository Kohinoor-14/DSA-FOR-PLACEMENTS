
class Solution {
public:
    void dfs(int node, vector<int>& visited,
             vector<vector<int>>& adj,
             vector<int>& indices) {

        visited[node] = 1;
        indices.push_back(node);

        for(int neighbour : adj[node]) {
            if(!visited[neighbour]) {
                dfs(neighbour, visited, adj, indices);
            }
        }
    }

    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {

        int n = s.size();

        vector<vector<int>> adj(n);

        for(auto p : pairs) {
            int u = p[0];
            int v = p[1];

            adj[u].push_back(v);
            adj[v].push_back(u);
        }

        vector<int> visited(n, 0);

        for(int i = 0; i < n; i++) {

            if(!visited[i]) {

                vector<int> indices;
                string chars = "";

                dfs(i, visited, adj, indices);

                for(int idx : indices) {
                    chars += s[idx];
                }

                sort(indices.begin(), indices.end());
                sort(chars.begin(), chars.end());

                for(int j = 0; j < indices.size(); j++) {
                    s[indices[j]] = chars[j];
                }
            }
        }

        return s;
    }
};
