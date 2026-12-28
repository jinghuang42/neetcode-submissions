// Rust 2021，评测平台提供 struct Solution。
// 约束：1 <= nums.len() <= 10_000，-1000 <= x <= 1000。
impl Solution {
    pub fn top_k_frequent(mut nums: Vec<i32>, k: i32) -> Vec<i32> {
        let k = k as usize;
        if nums.len() == k {
            return nums;
        }

        let mut cnt = [0u16; 2001];
        nums.retain(|&x| {
            let i = (x + 1000) as usize;
            cnt[i] += 1;
            cnt[i] == 1
        });

        if nums.len() > k {
            nums.select_nth_unstable_by_key(k, |&x| std::cmp::Reverse(cnt[(x + 1000) as usize]));
            nums.truncate(k);
        }
        nums
    }
}
