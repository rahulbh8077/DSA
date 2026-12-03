
class Solution {
public:
    vector<int> topologicalSort(
        int k,
        vector<vector<int>>& adj,
        vector<int>& indegree
    ) {
        queue<int> q;

        for (int i = 0; i < k; i++) {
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

        if (result.size() != k) {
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
        // Assign unique groups to ungrouped items
        int totalGroups = m;

        for (int i = 0; i < n; i++) {
            if (group[i] == -1) {
                group[i] = totalGroups++;
            }
        }

        // Graphs for item-level and group-level dependencies
        vector<vector<int>> itemAdj(n);
        vector<vector<int>> groupAdj(totalGroups);

        vector<int> itemIndegree(n, 0);
        vector<int> groupIndegree(totalGroups, 0);

        for (int i = 0; i < n; i++) {
            for (int prev : beforeItems[i]) {

                // Item dependency
                itemAdj[prev].push_back(i);
                itemIndegree[i]++;

                // Group dependency
                if (group[prev] != group[i]) {
                    groupAdj[group[prev]].push_back(group[i]);
                    groupIndegree[group[i]]++;
                }
            }
        }

        // Topological sorting of groups
        vector<int> sortedGroups =
            topologicalSort(totalGroups, groupAdj, groupIndegree);

        if (sortedGroups.empty() && totalGroups > 0) {
            return {};
        }

        // Topological sorting of items
        vector<int> sortedItems =
            topologicalSort(n, itemAdj, itemIndegree);

        if (sortedItems.empty() && n > 0) {
            return {};
        }

        // Store sorted items according to their groups
        vector<vector<int>> groupItems(totalGroups);

        for (int item : sortedItems) {
            groupItems[group[item]].push_back(item);
        }

        // Construct final answer
        vector<int> answer;

        for (int g : sortedGroups) {
            for (int item : groupItems[g]) {
                answer.push_back(item);
            }
        }

        return answer;
    }
};