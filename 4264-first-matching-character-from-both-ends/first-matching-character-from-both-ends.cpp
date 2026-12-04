
class Solution {
public:
    int firstMatchingIndex(string_view s) const noexcept {
        const int n = static_cast<int>(s.size());
        for (int i = 0; i < n; ++i) {
            if (s[i] == s[n - 1 - i]) {
                return i;
            }
        }
        return -1;
    }
};