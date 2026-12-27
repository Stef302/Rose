use std::time::Instant;
fn main() {
    let n = 200_000usize;
    let mut arr: Vec<u64> = Vec::with_capacity(n);
    let d = Instant::now();
    for i in 1..=n as u64 {
        arr.push(i);
    }
    let sum: u64 = arr.iter().sum();
    let ns = d.elapsed().as_nanos();
    println!("RESULT:{sum}");
    println!("INTERNAL_NS:{ns}");
}