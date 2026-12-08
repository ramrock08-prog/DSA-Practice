class Solution {
public:
    int minimumAverageDifference(const vector<int>& nums) {
        const int n = static_cast<int>(nums.size());
        long long total_sum = 0;
        for (int x : nums) {
            total_sum += x;
        }

        long long left_sum = 0;
        long long min_diff = numeric_limits<long long>::max();
        int best_idx = 0;

        for (int i = 0; i < n; ++i) {
            left_sum += nums[i];
            const long long left_avg = left_sum / (i + 1);

            long long right_avg = 0;
            if (i + 1 < n) {
                const long long right_sum = total_sum - left_sum;
                right_avg = right_sum / (n - i - 1);
            }

            const long long diff = llabs(left_avg - right_avg);
            if (diff < min_diff) {
                min_diff = diff;
                best_idx = i;
            }
        }

        return best_idx;
    }
};