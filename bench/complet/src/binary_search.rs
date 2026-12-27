use std::time::Instant;
fn main() {
    let n = 1_000_000usize;
    let mut arr: Vec<u64> = Vec::with_capacity(n);
    let mut s: u64 = 12345;
    for _ in 0..n {
        s = s.wrapping_mul(6364136223846793005).wrapping_add(1442695040888963407);
        arr.push(s >> 11);
    }
    arr.sort_unstable();
    let d = Instant::now();
    let mut found = 0u64;
    for q in 0..1_000_000u64 {
        let target = (q.wrapping_mul(2654435761)) >> 12;
        if let Ok(i) = arr.binary_search(&target) {
            let _ = i;
            found += 1;
        }
    }
    let ns = d.elapsed().as_nanos();
    println!("RESULT:{found}");
    println!("INTERNAL_NS:{ns}");
}