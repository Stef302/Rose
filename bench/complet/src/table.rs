use std::collections::HashMap;
use std::time::Instant;
fn main() {
    let n = 10_000usize;
    let mut map: HashMap<u64, u64> = HashMap::with_capacity(n);
    let d = Instant::now();
    for i in 0..n as u64 {
        map.insert(i, i * i);
    }
    let mut sum = 0u64;
    for i in 0..n as u64 {
        if let Some(&v) = map.get(&i) { sum += v; }
    }
    let ns = d.elapsed().as_nanos();
    println!("RESULT:{sum}");
    println!("INTERNAL_NS:{ns}");
}