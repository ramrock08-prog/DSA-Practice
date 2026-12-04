class Solution {
private:
    struct CSRGraph {
        int n;
        int edge_cnt = 0;
        vector<int> head;
        vector<int> to;
        vector<int> nxt;
        vector<int> indeg;

        CSRGraph(int nodes, int max_edges)
            : n(nodes), head(nodes, -1), to(max_edges), nxt(max_edges), indeg(nodes, 0) {}

        void addEdge(int u, int v) {
            to[edge_cnt] = v;
            nxt[edge_cnt] = head[u];
            head[u] = edge_cnt++;
            ++indeg[v];
        }
    };

    static bool topoSort(CSRGraph& g, vector<int>& order) {
        order.clear();
        order.reserve(g.n);

        int q_head = 0;
        for (int i = 0; i < g.n; ++i) {
            if (g.indeg[i] == 0) {
                order.push_back(i);
            }
        }

        while (q_head < static_cast<int>(order.size())) {
            int u = order[q_head++];
            for (int e = g.head[u]; e != -1; e = g.nxt[e]) {
                int v = g.to[e];
                if (--g.indeg[v] == 0) {
                    order.push_back(v);
                }
            }
        }

        return static_cast<int>(order.size()) == g.n;
    }

public:
    vector<int> sortItems(int n, int m, vector<int>& group, vector<vector<int>>& beforeItems) {
        int total_groups = m;
        for (int i = 0; i < n; ++i) {
            if (group[i] == -1) {
                group[i] = total_groups++;
            }
        }

        long long total_deps = 0;
        for (const auto& deps : beforeItems) {
            total_deps += static_cast<long long>(deps.size());
        }

        CSRGraph item_graph(n, static_cast<int>(total_deps));
        CSRGraph group_graph(total_groups, static_cast<int>(total_deps));

        for (int v = 0; v < n; ++v) {
            int gv = group[v];
            for (int u : beforeItems[v]) {
                item_graph.addEdge(u, v);
                int gu = group[u];
                if (gu != gv) {
                    group_graph.addEdge(gu, gv);
                }
            }
        }

        vector<int> group_order;
        if (!topoSort(group_graph, group_order)) {
            return {};
        }

        vector<int> item_order;
        if (!topoSort(item_graph, item_order)) {
            return {};
        }

        vector<int> grp_head(total_groups, -1);
        vector<int> grp_tail(total_groups, -1);
        vector<int> item_nxt(n, -1);

        for (int item : item_order) {
            int g = group[item];
            if (grp_head[g] == -1) {
                grp_head[g] = grp_tail[g] = item;
            } else {
                item_nxt[grp_tail[g]] = item;
                grp_tail[g] = item;
            }
        }

        vector<int> ans;
        ans.reserve(n);
        for (int g : group_order) {
            for (int cur = grp_head[g]; cur != -1; cur = item_nxt[cur]) {
                ans.push_back(cur);
            }
        }

        return ans;
    }
};