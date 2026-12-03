/*  1203. Sort Items by Groups Respecting Dependencies

There are n items each belonging to zero or one of m groups where group[i] is the group that the i-th item belongs to and 
it's equal to -1 if the i-th item belongs to no group. The items and the groups are zero indexed. A group can have no item belonging to it.

Return a sorted list of the items such that:

The items that belong to the same group are next to each other in the sorted list.
There are some relations between these items where beforeItems[i] is a list containing all the items that should come before the i-th item in the sorted array 
(to the left of the i-th item).
Return any solution if there is more than one solution and return an empty list if there is no solution.

Example 1:

Input: n = 8, m = 2, group = [-1,-1,1,0,0,1,0,-1], beforeItems = [[],[6],[5],[6],[3,6],[],[],[]]
Output: [6,3,4,1,5,2,0,7]
Example 2:

Input: n = 8, m = 2, group = [-1,-1,1,0,0,1,0,-1], beforeItems = [[],[6],[5],[6],[3],[],[4],[]]
Output: []
Explanation: This is the same as example 1 except that 4 needs to be before 6 in the sorted list.
 
Constraints:

1 <= m <= n <= 3 * 104
group.length == beforeItems.length == n
-1 <= group[i] <= m - 1
0 <= beforeItems[i].length <= n - 1
0 <= beforeItems[i][j] <= n - 1
i != beforeItems[i][j]
beforeItems[i] does not contain duplicates elements.   */


class Solution {
public:

    vector<int> topoSort(
        int n,
        vector<vector<int>>& adj
    ) {
        vector<int> indegree(n, 0);

        for (int u = 0; u < n; u++) {
            for (int v : adj[u]) {
                indegree[v]++;
            }
        }

        queue<int> q;

        for (int i = 0; i < n; i++) {
            if (indegree[i] == 0) {
                q.push(i);
            }
        }

        vector<int> result;

        while (!q.empty()) {
            int u = q.front();
            q.pop();

            result.push_back(u);

            for (int v : adj[u]) {
                indegree[v]--;

                if (indegree[v] == 0) {
                    q.push(v);
                }
            }
        }

        if (result.size() != n) {
            return {};
        }

        return result;
    }

    vector<int> sortItems(
        int n,
        int m,
        vector<int>& group,
        vector<vector<int>>& beforeItems
    ) {

        // Step 1: Assign unique groups
        // to items having group -1.

        for (int i = 0; i < n; i++) {
            if (group[i] == -1) {
                group[i] = m++;
            }
        }

        // Step 2: Create two graphs.

        vector<vector<int>> itemGraph(n);
        vector<vector<int>> groupGraph(m);

        // Step 3: Build dependency graphs.

        for (int i = 0; i < n; i++) {

            for (int prev : beforeItems[i]) {

                int u = prev;
                int v = i;

                itemGraph[u].push_back(v);

                if (group[u] != group[v]) {
                    groupGraph[group[u]].push_back(group[v]);
                }
            }
        }

        // Step 4: Topologically sort groups.

        vector<int> sortedGroups =
            topoSort(m, groupGraph);

        if (sortedGroups.empty()) {
            return {};
        }

        // Step 5: Topologically sort all items.

        vector<int> sortedItems =
            topoSort(n, itemGraph);

        if (sortedItems.empty()) {
            return {};
        }

        // Step 6: Collect items by group,
        // preserving their item-level order.

        vector<vector<int>> itemsInGroup(m);

        for (int item : sortedItems) {
            itemsInGroup[group[item]].push_back(item);
        }

        // Step 7: Construct final answer
        // following group-level order.

        vector<int> answer;

        for (int g : sortedGroups) {
            for (int item : itemsInGroup[g]) {
                answer.push_back(item);
            }
        }

        return answer;
    }
};

