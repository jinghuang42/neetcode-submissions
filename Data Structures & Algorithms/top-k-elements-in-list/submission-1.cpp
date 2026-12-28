class Solution {
public:
    vector<int> topKFrequent(vector<int>& nums, int k) {
        int cnt[2001] = {};
        vector<int> res;
        res.reserve(min<size_t>(nums.size(), 2001));

        for (int x : nums) {
            if (++cnt[x + 1000] == 1) {
                res.push_back(x);
            }
        }

        if (res.size() > k) {
            nth_element(res.begin(), res.begin() + k, res.end(),
                [&](int a, int b) {
                    return cnt[a + 1000] > cnt[b + 1000];
                });
            res.resize(k);
        }

        return res;
    }
};