use std::time::Instant;
use std::collections::VecDeque;
fn main() {
    let n = 1_000_000usize;
    let mut q: VecDeque<u64> = VecDeque::with_capacity(n);
    let d = Instant::now();
    for i in 0..n as u64 {
        q.push_back(i);
    }
    let mut sum = 0u64;
    while let Some(v) = q.pop_front() {
        sum += v;
    }
    let ns = d.elapsed().as_nanos();
    println!("RESULT:{sum}");
    println!("INTERNAL_NS:{ns}");
}