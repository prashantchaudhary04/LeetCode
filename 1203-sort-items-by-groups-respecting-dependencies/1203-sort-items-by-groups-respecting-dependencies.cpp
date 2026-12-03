
class Solution {
public:
    vector<int> topoSort(vector<vector<int>>& adj, vector<int>& indegree, vector<int>& nodes) {
        queue<int> q;

        for(auto node : nodes) {
            if(indegree[node] == 0)
                q.push(node);
        }

        vector<int> ans;

        while(!q.empty()) {
            int node = q.front();
            q.pop();

            ans.push_back(node);

            for(auto it : adj[node]) {
                indegree[it]--;

                if(indegree[it] == 0)
                    q.push(it);
            }
        }

        if(ans.size() != nodes.size())
            return {};

        return ans;
    }

    vector<int> sortItems(int n, int m, vector<int>& group, vector<vector<int>>& beforeItems) {

        // Assign separate groups to ungrouped items
        for(int i = 0; i < n; i++) {
            if(group[i] == -1)
                group[i] = m++;
        }

        vector<vector<int>> itemGraph(n);
        vector<vector<int>> groupGraph(m);

        vector<int> itemIndegree(n, 0);
        vector<int> groupIndegree(m, 0);

        vector<vector<int>> groupItems(m);

        for(int i = 0; i < n; i++) {
            groupItems[group[i]].push_back(i);

            for(auto prev : beforeItems[i]) {
                if(group[i] == group[prev]) {
                    itemGraph[prev].push_back(i);
                    itemIndegree[i]++;
                }
                else {
                    groupGraph[group[prev]].push_back(group[i]);
                    groupIndegree[group[i]]++;
                }
            }
        }

        // Topological sort of groups
        vector<int> groups(m);
        for(int i = 0; i < m; i++)
            groups[i] = i;

        vector<int> groupOrder = topoSort(groupGraph, groupIndegree, groups);

        if(groupOrder.empty())
            return {};

        vector<int> ans;

        // Topological sort of items inside each group
        for(auto g : groupOrder) {
            vector<int> items = topoSort(itemGraph, itemIndegree, groupItems[g]);

            if(items.size() != groupItems[g].size())
                return {};

            for(auto it : items)
                ans.push_back(it);
        }

        return ans;
    }
};
