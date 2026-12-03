
class Solution {
    bool dfs(int u, vector<vector<int>>& adj, vector<int>& vis, vector<int>& order) {
        vis[u] = 1;

        for (int v : adj[u]) {
            if (vis[v] == 1) return false;
            if (vis[v] == 0 && !dfs(v, adj, vis, order)) return false;
        }

        vis[u] = 2;
        order.push_back(u);
        return true;
    }

    vector<int> topo(vector<vector<int>>& adj) {
        int n = adj.size();
        vector<int> vis(n, 0), order;

        for (int i = 0; i < n; i++) {
            if (vis[i] == 0 && !dfs(i, adj, vis, order))
                return {};
        }

        reverse(order.begin(), order.end());
        return order;
    }

public:
    vector<int> sortItems(int n, int m, vector<int>& group,
                          vector<vector<int>>& beforeItems) {

        for (int i = 0; i < n; i++)
            if (group[i] == -1) group[i] = m++;

        vector<vector<int>> item(n), grp(m);

        for (int i = 0; i < n; i++) {
            for (int j : beforeItems[i]) {
                item[j].push_back(i);

                if (group[j] != group[i])
                    grp[group[j]].push_back(group[i]);
            }
        }

        vector<int> a = topo(item), b = topo(grp);

        if (a.empty() || b.empty()) return {};

        vector<vector<int>> v(m);

        for (int x : a)
            v[group[x]].push_back(x);

        vector<int> ans;

        for (int x : b)
            for (int y : v[x])
                ans.push_back(y);

        return ans;
    }
};
