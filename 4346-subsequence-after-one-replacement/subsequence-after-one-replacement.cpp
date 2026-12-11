class Solution {
public:
    bool canMakeSubsequence(string_view s, string_view t) const noexcept {
        const int n = static_cast<int>(s.size());
        const int m = static_cast<int>(t.size());
        if (n > m) return false;

        vector<int> next_start(n, -1);
        next_start[n - 1] = m;

        int r_pos = m - 1;
        for (int i = n - 2; i >= 0; --i) {
            const char target = s[i + 1];
            while (r_pos >= 0 && t[r_pos] != target) {
                --r_pos;
            }
            if (r_pos < 0) break;
            next_start[i] = r_pos;
            --r_pos;
        }
        int last_left = -1;
        int l_pos = 0;

        for (int k = 0; k < n; ++k) {
            if (next_start[k] != -1 && last_left + 2 <= next_start[k]) {
                return true;
            }

            const char target = s[k];
            while (l_pos < m && t[l_pos] != target) {
                ++l_pos;
            }
            if (l_pos == m) {
                last_left = -1;
                break;
            }
            last_left = l_pos;
            ++l_pos;
        }

        return last_left != -1;
    }
};