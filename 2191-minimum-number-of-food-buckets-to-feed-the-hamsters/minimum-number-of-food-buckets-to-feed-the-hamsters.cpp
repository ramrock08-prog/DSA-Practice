class Solution {
public:
    int minimumBuckets(const string& hamsters) {
        const int n = static_cast<int>(hamsters.size());
        int buckets = 0;
        int last_bucket = -2;

        for (int i = 0; i < n; ++i) {
            if (hamsters[i] != 'H') continue;

            if (last_bucket == i - 1) continue;

            if (i + 1 < n && hamsters[i + 1] == '.') {
                last_bucket = i + 1;
                ++buckets;
            } else if (i > 0 && hamsters[i - 1] == '.') {
                last_bucket = i - 1;
                ++buckets;
            } else {
                return -1;
            }
        }

        return buckets;
    }
};