class Solution {
public:
    vector<int> topKFrequent(vector<int>& nums, int k) {
        unordered_map<int, int> count;
        vector<vector<int>> bucket(nums.size() + 1);
        vector<int> res;

        // 1. 统计每个元素出现的次数
        for (int num : nums) {
            count[num]++;
        }

        // 2. 按照出现频率放入对应的桶
        for (auto& [num, freq] : count) {
            bucket[freq].push_back(num);
        }

        // 3. 从高频到低频遍历
        for (int i = nums.size(); i > 0; i--) {
            for (int num : bucket[i]) {
                res.push_back(num);

                if (res.size() == k) {
                    return res;
                }
            }
        }

        return res;
    }
};