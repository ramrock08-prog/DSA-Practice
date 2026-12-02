class Solution {
public:
    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = static_cast<int>(s.size());
        if (n <= 1 || pairs.empty()) return s;

        vector<int> parent(n), sz(n, 1);
        iota(parent.begin(), parent.end(), 0);

        auto find_set = [&](int x) {
            while (parent[x] != x) {
                parent[x] = parent[parent[x]]; // Path halving
                x = parent[x];
            }
            return x;
        };

        for (const auto& p : pairs) {
            int a = find_set(p[0]);
            int b = find_set(p[1]);
            if (a != b) {
                if (sz[a] < sz[b]) swap(a, b);
                parent[b] = a;
                sz[a] += sz[b];
            }
        }

        vector<int> head(n, -1), nxt(n, -1);
        for (int i = n - 1; i >= 0; --i) {
            int r = find_set(i);
            nxt[i] = head[r];
            head[r] = i;
        }

        array<int, 26> cnt{};
        vector<int> idxs;
        idxs.reserve(n);

        for (int r = 0; r < n; ++r) {
            if (head[r] == -1) continue;

            cnt.fill(0);
            idxs.clear();

            for (int cur = head[r]; cur != -1; cur = nxt[cur]) {
                idxs.push_back(cur);
                cnt[s[cur] - 'a']++;
            }

            int c = 0;
            for (int idx : idxs) {
                while (c < 26 && cnt[c] == 0) ++c;
                s[idx] = static_cast<char>('a' + c);
                --cnt[c];
            }
        }

        return s;
    }
};