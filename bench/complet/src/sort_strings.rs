use std::time::Instant;
fn main() {
    let n = 100_000usize;
    let mut arr: Vec<String> = Vec::with_capacity(n);
    for i in 0..n {
        arr.push(format!("key_{:08}", (i * 7919) % n));
    }
    let d = Instant::now();
    arr.sort();
    let ns = d.elapsed().as_nanos();
    let sum: usize = arr.iter().map(|s| s.len()).sum();
    println!("RESULT:{sum}");
    println!("INTERNAL_NS:{ns}");
}