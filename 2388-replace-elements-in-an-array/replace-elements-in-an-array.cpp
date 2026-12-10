class Solution {
public:
    vector<int> arrayChange(vector<int>& nums, const vector<vector<int>>& operations) {
        constexpr int MAX_VAL = 1000000;
        vector<int> pos(MAX_VAL + 1, -1);

        const int n = static_cast<int>(nums.size());
        for (int i = 0; i < n; ++i) {
            pos[nums[i]] = i;
        }

        for (const auto& op : operations) {
            const int old_val = op[0];
            const int new_val = op[1];
            const int idx = pos[old_val];

            nums[idx] = new_val;
            pos[old_val] = -1;
            pos[new_val] = idx;
        }

        return nums;
    }
};