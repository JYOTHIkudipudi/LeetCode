/* Count Strongly Connected Components

Given a directed graph with V vertices labeled from 0 to V - 1, represented by an adjacency list adj[][],
find the number of strongly connected components (SCCs) in the graph.

A strongly connected component is a maximal set of vertices in which every vertex is reachable from every other vertex in the same set.

Examples:

Input: adj[][] = [[1], [2], [0, 3], [4], [3, 5], []]
Output: 3
Explanation: The strongly connected components are: {0, 1, 2}, {3, 4} and {5}. Therefore, the total number of SCCs is 3.
 
Input: adj[][] = [[1], [2], [0]]
Output: 1
Explanation: All of the nodes are connected to each other. So, there's only one SCC.

Constraints:

1 ≤ adj.size() ≤ 105
0 ≤ adj[i][j] < adj.size()   */


class Solution {
public:

    void dfs1(int node, vector<vector<int>>& adj,
              vector<int>& vis, stack<int>& st) {

        vis[node] = 1;

        for (int v : adj[node]) {
            if (!vis[v]) {
                dfs1(v, adj, vis, st);
            }
        }

        st.push(node);
    }

    void dfs2(int node, vector<vector<int>>& rev,
              vector<int>& vis) {

        vis[node] = 1;

        for (int v : rev[node]) {
            if (!vis[v]) {
                dfs2(v, rev, vis);
            }
        }
    }

    int countSCC(vector<vector<int>>& adj) {

        int V = adj.size();

        vector<int> vis(V, 0);
        stack<int> st;

        // Step 1: DFS and finishing order
        for (int i = 0; i < V; i++) {
            if (!vis[i]) {
                dfs1(i, adj, vis, st);
            }
        }

        // Step 2: Reverse the graph
        vector<vector<int>> rev(V);

        for (int i = 0; i < V; i++) {
            for (int v : adj[i]) {
                rev[v].push_back(i);
            }
        }

        // Step 3: DFS in reverse finishing order
        fill(vis.begin(), vis.end(), 0);

        int count = 0;

        while (!st.empty()) {

            int node = st.top();
            st.pop();

            if (!vis[node]) {
                dfs2(node, rev, vis);
                count++;
            }
        }

        return count;
    }
};

