class Solution {
public:
    bool matchReplacement(string_view s, string_view sub, const vector<vector<char>>& mappings) {
        const int n = static_cast<int>(s.size());
        const int m = static_cast<int>(sub.size());
        if (m > n) return false;

        array<array<bool, 128>, 128> can_map{};
        for (const auto& pair : mappings) {
            const auto old_c = static_cast<unsigned char>(pair[0]);
            const auto new_c = static_cast<unsigned char>(pair[1]);
            can_map[old_c][new_c] = true;
        }

        const int max_start = n - m;
        for (int i = 0; i <= max_start; ++i) {
            bool matched = true;
            for (int j = 0; j < m; ++j) {
                const auto sc = static_cast<unsigned char>(s[i + j]);
                const auto subc = static_cast<unsigned char>(sub[j]);
                if (subc != sc && !can_map[subc][sc]) {
                    matched = false;
                    break;
                }
            }
            if (matched) return true;
        }

        return false;
    }
};