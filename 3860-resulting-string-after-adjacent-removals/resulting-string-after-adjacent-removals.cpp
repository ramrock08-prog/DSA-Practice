class Solution {
private:
    static inline bool isCircularAdjacent(char a, char b) noexcept {
        int diff = abs(static_cast<int>(a) - static_cast<int>(b));
        return diff == 1 || diff == 25;
    }

public:
    string resultingString(const string& s) {
        string res;
        res.reserve(s.size());

        for (char c : s) {
            if (!res.empty() && isCircularAdjacent(res.back(), c)) {
                res.pop_back();
            } else {
                res.push_back(c);
            }
        }

        return res;
    }
};