use std::time::Instant;
use std::collections::HashMap;
fn main() {
    let n = 100_000usize;
    let mut map: HashMap<String, u32> = HashMap::new();
    let d = Instant::now();
    for i in 0..n {
        let word = format!("mot_{:08}", (i * 7919) % n);
        *map.entry(word).or_insert(0) += 1;
    }
    let count = map.len();
    let ns = d.elapsed().as_nanos();
    println!("RESULT:{count}");
    println!("INTERNAL_NS:{ns}");
}