// Rust 2021，评测平台提供 struct Solution。
// 约束：1 <= nums.len() <= 10_000，-1000 <= x <= 1000，答案唯一。
impl Solution {
    pub fn top_k_frequent(mut nums: Vec<i32>, k: i32) -> Vec<i32> {
        const U: usize = 2001;
        const SMALL: usize = 1024;
        const CAP: usize = 64;
        const END: u16 = u16::MAX;

        let k = k as usize;
        if nums.len() == k {
            return nums;
        }

        let mut cnt = [0u16; U];
        if nums.len() <= SMALL {
            // 每个节点保存数值编号和下一个节点，因此建完桶就能复用 nums。
            let mut head = [END; SMALL + 1];
            let mut nodes = [(0u16, END); SMALL];
            let mut high = 0;
            for (i, &x) in nums.iter().enumerate() {
                let id = (x + 1000) as usize;
                cnt[id] += 1;
                let f = cnt[id] as usize;
                nodes[i] = (id as u16, head[f]);
                head[f] = i as u16;
                high = high.max(f);
            }

            nums.clear();
            for f in (1..=high).rev() {
                let mut node = head[f];
                while node != END {
                    let (id, next) = nodes[node as usize];
                    // 只保留最后一次出现的记录，避免重复返回同一个值。
                    if cnt[id as usize] as usize == f {
                        nums.push(i32::from(id) - 1000);
                        if nums.len() == k {
                            return nums;
                        }
                    }
                    node = next;
                }
            }
            return nums;
        }

        // 两路交替计数，减轻重复更新同一计数器造成的数据依赖。
        let mut other = [0u16; U];
        let mut chunks = nums.chunks_exact(4);
        for group in &mut chunks {
            cnt[(group[0] + 1000) as usize] += 1;
            other[(group[1] + 1000) as usize] += 1;
            cnt[(group[2] + 1000) as usize] += 1;
            other[(group[3] + 1000) as usize] += 1;
        }
        for &x in chunks.remainder() {
            cnt[(x + 1000) as usize] += 1;
        }
        for (a, b) in cnt.iter_mut().zip(&other) {
            *a += *b;
        }

        // 0 号桶不读取。频率 >= 64 的值合并到最高桶，真实频率仍在 cnt 中。
        let mut head = [END; CAP + 1];
        let mut next = [END; U];
        for (id, &count) in cnt.iter().enumerate() {
            let f = (count as usize).min(CAP);
            next[id] = head[f];
            head[f] = id as u16;
        }

        nums.clear();
        for f in (1..=CAP).rev() {
            let mut id = head[f];
            while id != END {
                nums.push(i32::from(id) - 1000);
                id = next[id as usize];
            }
            if nums.len() >= k {
                break;
            }
        }

        // 答案唯一，只有最高桶的候选过多时才需要按真实频率筛选。
        if nums.len() > k {
            nums.select_nth_unstable_by_key(k, |&x| std::cmp::Reverse(cnt[(x + 1000) as usize]));
            nums.truncate(k);
        }
        nums
    }
}

