use std::time::Instant;
fn main() {
    let mut total: u64 = 0;
    let t0 = Instant::now();
    for a in 1..=10000000u64 {
        total += a * a;
    }
    let ns = t0.elapsed().as_nanos() as i64;
    println!("RESULT:{}", total);
    println!("INTERNAL_NS:{}", ns);
}