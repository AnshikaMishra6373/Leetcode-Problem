
class Solution {
public:
    vector<int> topSort(vector<vector<int>>& adj, vector<int>& indegree) {
        queue<int> q;

        for (int i = 0; i < indegree.size(); i++) {
            if (indegree[i] == 0) {
                q.push(i);
            }
        }

        vector<int> ans;

        while (!q.empty()) {
            int u = q.front();
            q.pop();

            ans.push_back(u);

            for (int v : adj[u]) {
                indegree[v]--;

                if (indegree[v] == 0) {
                    q.push(v);
                }
            }
        }

        if (ans.size() != adj.size()) {
            return {};
        }

        return ans;
    }

    vector<int> sortItems(int n, int m, vector<int>& group,
                          vector<vector<int>>& beforeItems) {

        // Assign unique groups to ungrouped items
        for (int i = 0; i < n; i++) {
            if (group[i] == -1) {
                group[i] = m++;
            }
        }

        // Graphs for items and groups
        vector<vector<int>> itemAdj(n);
        vector<vector<int>> groupAdj(m);

        vector<int> itemIndegree(n, 0);
        vector<int> groupIndegree(m, 0);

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

        // Sort groups
        vector<int> groupOrder = topSort(groupAdj, groupIndegree);

        if (groupOrder.empty()) {
            return {};
        }

        // Sort items
        vector<int> itemOrder = topSort(itemAdj, itemIndegree);

        if (itemOrder.empty()) {
            return {};
        }

        // Store sorted items group-wise
        vector<vector<int>> groupItems(m);

        for (int item : itemOrder) {
            groupItems[group[item]].push_back(item);
        }

        // Build final answer
        vector<int> ans;

        for (int g : groupOrder) {
            for (int item : groupItems[g]) {
                ans.push_back(item);
            }
        }

        return ans;
    }
};
