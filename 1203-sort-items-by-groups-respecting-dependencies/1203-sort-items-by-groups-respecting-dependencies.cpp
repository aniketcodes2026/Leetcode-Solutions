
class Solution {
public:
    vector<int> sortItems(int n, int m, vector<int>& group,
                          vector<vector<int>>& beforeItems) {

        for (int i = 0; i < n; i++) {
            if (group[i] == -1)
                group[i] = m++;
        }

        vector<vector<int>> itemGraph(n);
        vector<int> itemIndegree(n, 0);

        vector<vector<int>> groupGraph(m);
        vector<int> groupIndegree(m, 0);

        for (int i = 0; i < n; i++) {
            for (int j : beforeItems[i]) {
                if (group[i] == group[j]) {
                    itemGraph[j].push_back(i);
                    itemIndegree[i]++;
                } else {
                    groupGraph[group[j]].push_back(group[i]);
                    groupIndegree[group[i]]++;
                }
            }
        }

        auto topo = [](vector<vector<int>>& graph, vector<int>& indegree) {
            vector<int> ans;
            queue<int> q;

            for (int i = 0; i < indegree.size(); i++) {
                if (indegree[i] == 0)
                    q.push(i);
            }

            while (!q.empty()) {
                int u = q.front();
                q.pop();

                ans.push_back(u);

                for (int v : graph[u]) {
                    indegree[v]--;

                    if (indegree[v] == 0)
                        q.push(v);
                }
            }

            if (ans.size() != graph.size())
                return vector<int>();

            return ans;
        };

        vector<int> itemOrder = topo(itemGraph, itemIndegree);
        vector<int> groupOrder = topo(groupGraph, groupIndegree);

        if (itemOrder.empty() && n > 0)
            return {};
        if (groupOrder.empty() && m > 0)
            return {};

        vector<vector<int>> groupedItems(m);

        for (int item : itemOrder)
            groupedItems[group[item]].push_back(item);

        vector<int> ans;

        for (int g : groupOrder) {
            for (int item : groupedItems[g])
                ans.push_back(item);
        }

        return ans;
    }
};
