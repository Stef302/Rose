use std::time::Instant;
fn main() {
    let n = 100_000usize;
    let mut a: Vec<u64> = Vec::with_capacity(n);
    let mut b: Vec<u64> = Vec::with_capacity(n);
    let mut s: u64 = 12345;
    for _ in 0..n {
        s = s.wrapping_mul(6364136223846793005).wrapping_add(1442695040888963407);
        a.push(s >> 11);
    }
    s = 54321;
    for _ in 0..n {
        s = s.wrapping_mul(6364136223846793005).wrapping_add(1442695040888963407);
        b.push(s >> 11);
    }
    let mut c: Vec<u64> = Vec::with_capacity(2 * n);
    c.extend_from_slice(&a);
    c.extend_from_slice(&b);
    let d = Instant::now();
    c.sort_unstable();
    let ns = d.elapsed().as_nanos();
    let sum: u64 = c.iter().step_by(2).sum();
    println!("RESULT:{sum}");
    println!("INTERNAL_NS:{ns}");
}