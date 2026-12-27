use std::time::Instant;
fn main() {
    let n = 1_000_000usize;
    let mut stack: Vec<u64> = Vec::with_capacity(n);
    let d = Instant::now();
    for i in 0..n as u64 {
        stack.push(i);
    }
    let mut sum = 0u64;
    while let Some(v) = stack.pop() {
        sum += v;
    }
    let ns = d.elapsed().as_nanos();
    println!("RESULT:{sum}");
    println!("INTERNAL_NS:{ns}");
}