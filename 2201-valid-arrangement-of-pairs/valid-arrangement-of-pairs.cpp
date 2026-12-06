class Solution {
public:
    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {
        int m = static_cast<int>(pairs.size());
        unordered_map<int, int> to_id;
        to_id.reserve(m * 2);
        vector<int> rev_id;
        rev_id.reserve(m * 2);

        auto get_id = [&](int val) -> int {
            auto [it, inserted] = to_id.emplace(val, static_cast<int>(rev_id.size()));
            if (inserted) {
                rev_id.push_back(val);
            }
            return it->second;
        };

        vector<pair<int, int>> edges;
        edges.reserve(m);
        for (const auto& p : pairs) {
            edges.emplace_back(get_id(p[0]), get_id(p[1]));
        }

        int V = static_cast<int>(rev_id.size());
        vector<int> in_deg(V, 0), out_deg(V, 0);
        vector<vector<int>> adj(V);
        for (int i = 0; i < V; ++i) {
            adj[i].reserve(2);
        }

        for (int idx = 0; idx < m; ++idx) {
            auto [u, v] = edges[idx];
            adj[u].push_back(v);
            ++out_deg[u];
            ++in_deg[v];
        }

        int start = edges[0].first;
        for (int i = 0; i < V; ++i) {
            if (out_deg[i] - in_deg[i] == 1) {
                start = i;
                break;
            }
        }

        vector<int> stk;
        stk.reserve(m + 1);
        stk.push_back(start);

        vector<int> path;
        path.reserve(m + 1);

        while (!stk.empty()) {
            int u = stk.back();
            if (!adj[u].empty()) {
                int v = adj[u].back();
                adj[u].pop_back();
                stk.push_back(v);
            } else {
                path.push_back(u);
                stk.pop_back();
            }
        }

        reverse(path.begin(), path.end());

        vector<vector<int>> ans;
        ans.reserve(m);
        for (int i = 0; i + 1 < static_cast<int>(path.size()); ++i) {
            ans.push_back({rev_id[path[i]], rev_id[path[i + 1]]});
        }

        return ans;
    }
};