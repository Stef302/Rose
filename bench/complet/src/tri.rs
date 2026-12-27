use std::time::Instant;
fn main() {
    let n = 1_000_000usize;
    let mut arr: Vec<u64> = Vec::with_capacity(n);
    let mut s: u64 = 12345;
    for _ in 0..n {
        s = s.wrapping_mul(6364136223846793005).wrapping_add(1442695040888963407);
        arr.push(s >> 11);
    }
    let d = Instant::now();
    arr.sort_unstable();
    let ns = d.elapsed().as_nanos();
    let sum: u64 = arr.iter().step_by(2).sum();
    println!("RESULT:{sum}");
    println!("INTERNAL_NS:{ns}");
}