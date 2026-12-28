#include <algorithm>
#include <cstddef>
#include <vector>
using namespace std;

class Solution {
    static constexpr int U = 2001, offset = 1000;
    static constexpr int smallLimit = 1024, cap = 64;

    // 小数组直接将每次出现的位置放入对应的桶。
    static vector<int> smallInput(const vector<int>& nums, int k) {
        const int n = int(nums.size());
        unsigned short cnt[U] = {};
        short head[smallLimit + 1], next[smallLimit];
        fill_n(head, n + 1, -1);

        int high = 0;
        for (int i = 0; i < n; ++i) {
            int f = ++cnt[nums[i] + offset];
            next[i] = head[f];
            head[f] = i;
            high = max(high, f);
        }

        vector<int> ans(k);
        int p = 0;
        for (int f = high; f > 0; --f) {
            for (int i = head[f]; i != -1; i = next[i]) {
                int x = nums[i];
                // 只取 x 最后一次出现的位置，跳过低频桶里的旧记录。
                if (cnt[x + offset] == f) {
                    ans[p++] = x;
                    if (p == k) return ans;
                }
            }
        }
        return ans;
    }

public:
    vector<int> topKFrequent(vector<int>& nums, int k) {
        const size_t n = nums.size();
        if (k <= 0) return {};
        if (n == size_t(k)) return nums;
        if (n <= smallLimit) return smallInput(nums, k);

        // 两张表交替计数，减少重复写同一位置时的等待。
        int cnt[U] = {}, other[U] = {};
        size_t i = 0;
        for (; i + 3 < n; i += 4) {
            ++cnt[nums[i] + offset];
            ++other[nums[i + 1] + offset];
            ++cnt[nums[i + 2] + offset];
            ++other[nums[i + 3] + offset];
        }
        for (; i < n; ++i) ++cnt[nums[i] + offset];
        for (int j = 0; j < U; ++j) cnt[j] += other[j];

        // 频率 1 到 63 各用一个桶。频率至少为 64 的值共用最高桶。
        int head[cap + 1], next[U];
        fill_n(head, cap + 1, -1);
        for (int j = 0; j < U; ++j) {
            int f = min(cnt[j], cap);
            next[j] = head[f];
            head[f] = j;
        }

        int keys[U], m = 0;
        for (int f = cap; f > 0 && m < k; --f)
            for (int j = head[f]; j != -1; j = next[j])
                keys[m++] = j - offset;

        // 答案唯一时，只有最高桶里的候选太多，才需要按真实频率筛选。
        if (m > k) {
            nth_element(keys, keys + k, keys + m, [&](int x, int y) {
                return cnt[x + offset] > cnt[y + offset];
            });
        }
        return vector<int>(keys, keys + k);
    }
};

